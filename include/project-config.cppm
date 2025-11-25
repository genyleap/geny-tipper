module;
#include <string>
#include <sstream>
#include <fstream>
#include <mutex>
#include <stdexcept>

import cell.utility.json;

export module cell.project;

export namespace settings {

using json::value;
using json::parse_from_stream;
using json::write_string;
using json::get_string;
using json::get_int;

/// ProjectSettings: Singleton to hold global project configuration
class ProjectSettings {
private:
    value root;
    mutable std::mutex mtx;

    // Private constructor
    ProjectSettings() {
        root = json::create_value();
        // Default project info
        root["project"]["name"] = "Unnamed";
        root["project"]["version"] = "0.0.1";
        root["project"]["description"] = "";
        // Default network info
        root["network"]["user_agent"] = "MyApp/1.0";
        root["network"]["timeout_ms"] = 5000;

        // Try to load from default file silently
        std::string err;
        load_from_file("config.json", &err);
    }

    // Delete copy/move
    ProjectSettings(const ProjectSettings&) = delete;
    ProjectSettings& operator=(const ProjectSettings&) = delete;

public:
    static ProjectSettings& instance() {
        static ProjectSettings inst;
        return inst;
    }

    /// Load settings from JSON file
    bool load_from_file(const std::string& filename, std::string* error = nullptr) {
        std::lock_guard lock(mtx);
        std::ifstream ifs(filename);
        if(!ifs.is_open()) {
            if(error) *error = "Cannot open file: " + filename;
            return false;
        }
        return parse_from_stream(ifs, root, error);
    }

    /// Save settings to JSON file
    bool save_to_file(const std::string& filename, std::string* error = nullptr) const {
        std::lock_guard lock(mtx);
        try {
            std::ofstream ofs(filename);
            if(!ofs.is_open()) {
                if(error) *error = "Cannot open file: " + filename;
                return false;
            }
            ofs << write_string(root);
            return true;
        } catch(const std::exception& e) {
            if(error) *error = e.what();
            return false;
        }
    }

    // Project info
    std::string project_name() const { std::lock_guard lock(mtx); return get_string(root["project"]["name"]); }
    void project_name(const std::string& name) { std::lock_guard lock(mtx); root["project"]["name"] = name; }

    std::string project_version() const { std::lock_guard lock(mtx); return get_string(root["project"]["version"]); }
    void project_version(const std::string& ver) { std::lock_guard lock(mtx); root["project"]["version"] = ver; }

    std::string project_description() const { std::lock_guard lock(mtx); return get_string(root["project"]["description"]); }
    void project_description(const std::string& desc) { std::lock_guard lock(mtx); root["project"]["description"] = desc; }

    // Network info
    std::string user_agent() const { std::lock_guard lock(mtx); return get_string(root["network"]["user_agent"]); }
    void user_agent(const std::string& ua) { std::lock_guard lock(mtx); root["network"]["user_agent"] = ua; }

    int timeout_ms() const { std::lock_guard lock(mtx); return get_int(root["network"]["timeout_ms"]); }
    void timeout_ms(int t) { std::lock_guard lock(mtx); root["network"]["timeout_ms"] = t; }

    // Access underlying JSON
    value& json_root() { return root; }
    const value& json_root() const { return root; }
};

} // namespace settings
