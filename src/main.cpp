import <thread>;
import <chrono>;
import <atomic>;
import <regex>;
import <sstream>;
import <algorithm>;
import <vector>;
import <set>;
import <map>;

import curl;
import cell.utility.json;

/**
 * @brief Stores information about seen casts.
 */
struct SeenCast {
    std::string timestamp;
    int count{0};
    bool is_new{true};
};

/**
 * @brief Represents a tip command extracted from text.
 */
struct TipCommand {
    bool is_split{false};      ///< Equal distribution flag
    std::string token;
    int amount{0};
    std::vector<std::string> users;
};

/**
 * @brief Parses a text to extract a tip command.
 */
std::optional<TipCommand> parse_tip(std::string_view text) {
    std::string s{text};
    std::regex multi{"\\s+"};
    s = std::regex_replace(s, multi, " ");

    TipCommand cmd;
    static const std::set<std::string> valid_commands{"split"};

    std::smatch m;
    bool command_found = false;
    for (auto& c : valid_commands) {
        std::regex cmd_re("\\b" + c + "\\b", std::regex::icase);
        if (std::regex_search(s, m, cmd_re)) {
            cmd.is_split = true;
            s = std::regex_replace(s, cmd_re, "");
            command_found = true;
            break;
        }
    }

    std::regex tip_re(R"((\$[A-Za-z0-9_]+)\s*([0-9]+)|([0-9]+)\s*(\$[A-Za-z0-9_]+))",
                      std::regex::icase);
    if (!std::regex_search(s, m, tip_re)) return std::nullopt;

    if (m[1].matched && m[2].matched) {
        cmd.token = m[1];
        cmd.amount = std::stoi(m[2]);
    } else if (m[3].matched && m[4].matched) {
        cmd.amount = std::stoi(m[3]);
        cmd.token = m[4];
    }

    std::regex user_re{"@(\\w+)"};
    for (auto it = std::sregex_iterator(s.begin(), s.end(), user_re);
         it != std::sregex_iterator(); ++it)
        cmd.users.push_back((*it)[1]);

    if (cmd.users.size() > 1 && !command_found) return std::nullopt;

    return cmd;
}

/**
 * @brief Checks if a text matches known spam patterns.
 */
bool is_spam(const std::string& text) {
    static const std::vector<std::regex> spam_patterns{
        std::regex(R"(Just completed \d+ tasks and earned .* \$GENY)", std::regex::icase),
        std::regex(R"(Building my digital DNA with @genyleap)", std::regex::icase),
        std::regex(R"(From Effort to Achievement – \$GENY Helps You Share Your Path!)",
                    std::regex::icase)
    };
    for (auto& re : spam_patterns)
        if (std::regex_search(text, re)) return true;
    return false;
}

auto single_line = [](std::string s) {
    std::replace(s.begin(), s.end(), '\n', ' ');
    return s;
};

auto current_time_str = []() -> std::string {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    return std::string(buf);
};

auto print_total_casts = [](uint64_t total, const std::string& last_update) {
    std::cout << "\r\033[K\033[1;36mTotal Casts Seen: "
              << total
              << " | Last Update: "
              << last_update
              << "\033[0m"
              << std::flush;
};

/**
 * @brief Fetch username + ETH by FID.
 */
std::pair<std::string, std::string> fetch_user_by_fid(const std::string& fid,
                                                      const std::string& api_key) {
    if (fid.empty()) return {"", ""};

    curl::RequestOptions opt;
    opt.url = "https://api.neynar.com/v2/farcaster/user/bulk/";
    opt.query_params = { {"fids", fid} };
    opt.headers = { {"x-api-key", api_key}, {"x-neynar-experimental", "true"} };

    auto resp = curl::request_sync(opt);
    json::value root;
    std::istringstream ss(resp.body);
    std::string errs;
    if (!json::parse_from_stream(ss, root, &errs)) return {"", ""};

    auto& users = root["users"];
    if (!users.isArray() || users.empty()) return {"", ""};

    auto& u = users[0];

    std::string username;
    if (u.isMember("username"))
        username = u["username"].asString();

    std::string eth;
    auto& primary = u["verified_addresses"]["primary"];
    if (primary.isMember("eth_address"))
        eth = primary["eth_address"].asString();

    return {username, eth};
}

/**
 * @brief Fetch primary ETH for username.
 */
std::string fetch_user_eth(const std::string& username, const std::string& api_key,
                           int max_retries = 5) {
    if (username.empty()) return "";

    for (int attempt = 0; attempt < max_retries; ++attempt) {
        curl::RequestOptions opt;
        opt.url = "https://api.neynar.com/v2/farcaster/user/search/";
        opt.query_params = { {"limit","1"}, {"q", username} };
        opt.headers = { {"x-api-key", api_key}, {"x-neynar-experimental","true"} };
        auto resp = curl::request_sync(opt);

        json::value root;
        std::istringstream ss(resp.body);
        std::string errs;
        if (json::parse_from_stream(ss, root, &errs)) {
            auto& users = root["result"]["users"];
            if (users.isArray() && !users.empty()) {
                auto& primary = users[0]["verified_addresses"]["primary"];
                if (primary.isMember("eth_address"))
                    return primary["eth_address"].asString();
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    return "";
}

int main() {
    using namespace std::chrono_literals;
    using namespace json;

    const std::string api_url   = "https://api.neynar.com/v2/farcaster/cast/search/";
    const std::string api_key   = "NEYNAR_API_DOCS";
    const std::string channel   = "geny";

    std::mutex seen_mutex;
    std::map<std::string, SeenCast> seen;
    std::atomic<bool> running{true};
    std::atomic<uint64_t> total_casts{0};

    auto callback = [&](curl::HttpResponse response) {
        try {
            value root;
            std::string errs;
            std::istringstream ss(response.body);

            if (!json::parse_from_stream(ss, root, &errs)) {
                std::lock_guard lock(seen_mutex);
                std::println("[Error] JSON parse failed: {}", errs);
                return;
            }

            auto& casts = root["result"]["casts"];
            std::vector<std::string> positive;

            for (size_t i = 0; i < array_size(casts); ++i) {
                auto& cast = array_at(casts, i);

                std::string hash      = get_string(cast["hash"]);
                std::string username  = get_string(cast["author"]["username"]);
                std::string display_name = get_string(cast["author"]["display_name"]);
                std::string pfp_url   = get_string(cast["author"]["pfp_url"]);
                std::string timestamp = get_string(cast["timestamp"]);
                std::string text      = get_string(cast["text"]);

                int followers = get_int(cast["author"]["follower_count"]);
                int following = get_int(cast["author"]["following_count"]);
                int likes     = get_int(cast["reactions"]["likes_count"]);
                int recasts   = get_int(cast["reactions"]["recasts_count"]);

                double score = 0.0;
                if (cast["author"].isMember("score") && cast["author"]["score"].isNumeric())
                    score = cast["author"]["score"].asDouble();
                else if (cast["author"].isMember("experimental") &&
                         cast["author"]["experimental"].isMember("neynar_user_score"))
                    score = cast["author"]["experimental"]["neynar_user_score"].asDouble();

                std::string hash_short = hash.substr(0, 10);
                std::string link = "https://farcaster.xyz/" + username + "/" + hash_short;

                bool fresh = false;
                {
                    std::lock_guard lock(seen_mutex);

                    auto it = seen.find(hash);
                    if (it == seen.end()) {
                        seen[hash] = SeenCast{timestamp, 1, true};
                        fresh = true;
                        total_casts++;
                    } else {
                        it->second.count++;
                    }
                }

                auto tip_opt = parse_tip(text);
                if (!fresh || !tip_opt.has_value() || is_spam(text)) continue;
                auto tip = tip_opt.value();

// Determine actual TIP recipient and Sender/Post Owner
// ---------------------------------------
std::map<std::string, std::string> user_eth;
bool invalid = false;

// Sender ETH (author of cast)
std::string sender_username = username;
std::string sender_eth = fetch_user_eth(sender_username, api_key);
if (sender_eth.empty()) continue;

// Determine Post Owner
std::string post_owner_username;
std::string post_owner_eth;

if (cast.isMember("parent_author") && cast["parent_author"].isMember("fid")) {
    std::string parent_fid = std::to_string(cast["parent_author"]["fid"].asUInt64());
    auto [u_name, u_eth] = fetch_user_by_fid(parent_fid, api_key);
    if (u_name.empty() || u_eth.empty()) { invalid = true; }
    else { post_owner_username = u_name; post_owner_eth = u_eth; }
} else {
    post_owner_username = sender_username;
    post_owner_eth = sender_eth;
}

// Determine TIP recipients
if (!tip.users.empty()) {
    for (auto& u : tip.users) {
        auto eth = fetch_user_eth(u, api_key);
        if (eth.empty()) { invalid = true; break; }
        user_eth[u] = eth;
    }
} else {
    // default TIP goes to Post Owner
    user_eth[post_owner_username] = post_owner_eth;
}

if (invalid) continue;

// ---------------------------
// Format TIP output
// ---------------------------
std::ostringstream out;
out << "[" << timestamp << "] " << sender_username
    << " (" << display_name << ")\n"
    // << "  PFP: " << pfp_url << "\n"
    // << "  Followers: " << followers << ", Following: " << following << "\n"
    // << "  Score: " << score << ", Likes: " << likes << ", Recasts: " << recasts << "\n"
    << "  Text: " << single_line(text) << "\n"
    << "  Link: " << link << "\n"
    << "  Sender ETH: " << sender_eth << "\n";

out << "TIP:\n";
if (tip.is_split && user_eth.size() > 1) {
    int per = tip.amount / static_cast<int>(user_eth.size());
    for (auto& [u, eth] : user_eth)
        out << "  " << u << " -> " << per << " " << tip.token
            << " | ETH: " << eth << "\n";
} else {
    for (auto& [u, eth] : user_eth)
        out << "  " << u << " -> " << tip.amount << " " << tip.token
            << " | ETH: " << eth << "\n";
}

out << "Post Owner:\n"
    << "  " << post_owner_username
    << " | ETH: " << post_owner_eth << "\n";

positive.push_back(out.str());

            }

            std::string last_update = current_time_str();

            if (!positive.empty()) {
                std::println("\n=== TIP Casts ===");
                for (auto& s : positive)
                    std::println("\033[1;32m{}\033[0m", s);
            }

            print_total_casts(total_casts.load(), last_update);

        } catch (const std::exception& e) {
            std::lock_guard lock(seen_mutex);
            std::println("[Exception] {}", e.what());
        }
    };

    auto poller = [&]() {
        while (running.load()) {
            curl::RequestOptions opt;
            opt.url = api_url;
            opt.query_params = {
                {"limit","32"},
                {"sort_type","desc_chron"},
                {"mode","hybrid"},
                {"q","$GENY"},
                {"channel_id", channel}
            };
            opt.headers = {
                {"x-api-key", api_key},
                {"x-neynar-experimental","true"},
                {"User-Agent", "GenyleapBot/1.0 (C++23; compez.eth)"}
            };
            curl::request_async(opt, callback);
            std::this_thread::sleep_for(10s);
        }
    };

    std::thread thread_poll(poller);

    std::println("Genyleap Tipper running... Press Enter to stop.");
    std::cin.get();

    running = false;
    thread_poll.join();

    std::println("\nBot stopped.");
    return 0;
}
