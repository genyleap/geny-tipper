/*!
 * @file        curl_module.cppm
 * @brief       Lightweight asynchronous HTTP client module using libcurl.
 * @details     Provides asynchronous GET, POST, PUT, PATCH, and DELETE requests with headers, query parameters, rate-limiting, and retries.
 * @author      <a href='https://github.com/thecompez'>Kambiz Asadzadeh</a>
 * @package     Genyleap
 * @since       14 Nov 2025
 * @license     https://github.com/genyleap/cell/blob/main/LICENSE.md
 */

module;

/* Global includes */
#include <curl/curl.h>
#include <string>
#include <map>
#include <vector>
#include <optional>
#include <stdexcept>
#include <future>
#include <thread>
#include <chrono>
#include <mutex>
#include <memory>
#include <queue>
#include <iostream>

export module curl;

export import <string>;
export import <vector>;
export import <map>;
export import <optional>;
export import <stdexcept>;
export import <future>;
export import <thread>;
export import <chrono>;
export import <mutex>;
export import <memory>;
export import <queue>;
export import <iostream>;
export import <utility>;
export import <functional>;

export import cell.project;

using namespace settings;

export namespace curl {

    enum class HttpMethod { GET, POST, PUT, PATCH, DELETE };

    struct HttpResponse {
        long status_code{0};
        std::string body;
        std::map<std::string,std::string> headers;
    };

    struct RequestOptions {
        std::string url;
        HttpMethod method{HttpMethod::GET};
        std::optional<std::string> body;
        std::map<std::string,std::string> headers;
        std::map<std::string,std::string> query_params;
        std::string user_agent;
        long timeout_seconds{15};
        long max_redirects{5};
        bool follow_redirects{true};
        int retry_count{3};
        std::chrono::milliseconds retry_delay{500};

        RequestOptions()
            : user_agent(settings::ProjectSettings::instance().user_agent())
        {}
    };

    using Callback = std::function<void(HttpResponse)>;

    [[nodiscard]] void request_async(const RequestOptions& options, Callback cb);
    [[nodiscard]] void multi_request_async(const std::vector<RequestOptions>& requests, Callback cb);

    /*!
     * @brief Synchronous HTTP request.
     * @param options RequestOptions for the request.
     * @return HttpResponse with body, headers, and status code.
     */
    [[nodiscard]] HttpResponse request_sync(const RequestOptions& options);

}

namespace curl {

    static size_t write_callback(void* contents, size_t size, size_t nmemb, void* userp) {
        auto* buffer = static_cast<std::string*>(userp);
        buffer->append(static_cast<char*>(contents), size * nmemb);
        return size * nmemb;
    }

    static size_t header_callback(char* buffer, size_t size, size_t nitems, void* userdata) {
        auto* headers = static_cast<std::map<std::string,std::string>*>(userdata);
        std::string line(buffer, size * nitems);
        auto pos = line.find(':');
        if(pos != std::string::npos){
            std::string key = line.substr(0,pos);
            std::string value = line.substr(pos+1);
            value.erase(0,value.find_first_not_of(" \t\r\n"));
            value.erase(value.find_last_not_of(" \t\r\n")+1);
            headers->emplace(std::move(key), std::move(value));
        }
        return size * nitems;
    }

    static std::string build_query_string(const std::map<std::string,std::string>& params) {
        if(params.empty()) return "";
        std::string q="?";
        bool first=true;
        for(auto &[k,v]:params){
            if(!first) q+="&"; else first=false;
            q+=k+"="+v;
        }
        return q;
    }

    static void set_method(CURL* curl, HttpMethod method){
        switch(method){
            case HttpMethod::GET: break;
            case HttpMethod::POST: curl_easy_setopt(curl,CURLOPT_POST,1L); break;
            case HttpMethod::PUT: curl_easy_setopt(curl,CURLOPT_CUSTOMREQUEST,"PUT"); break;
            case HttpMethod::PATCH: curl_easy_setopt(curl,CURLOPT_CUSTOMREQUEST,"PATCH"); break;
            case HttpMethod::DELETE: curl_easy_setopt(curl,CURLOPT_CUSTOMREQUEST,"DELETE"); break;
        }
    }

    class CurlHandle {
    public:
        CurlHandle() : handle(curl_easy_init()) {
            if(!handle) throw std::runtime_error("Failed to init CURL");
        }
        ~CurlHandle(){ if(handle) curl_easy_cleanup(handle); }
        CURL* get() const { return handle; }
        CurlHandle(const CurlHandle&) = delete;
        CurlHandle& operator=(const CurlHandle&) = delete;
        CurlHandle(CurlHandle&& other) noexcept : handle(std::exchange(other.handle,nullptr)) {}
        CurlHandle& operator=(CurlHandle&& other) noexcept { handle=std::exchange(other.handle,nullptr); return *this; }
    private:
        CURL* handle;
    };

    void request_async(const RequestOptions& options, Callback cb){
        std::thread([options, cb]() {
            curl_global_init(CURL_GLOBAL_DEFAULT);
            HttpResponse response;
            int attempt=0;
            std::string url = options.url + build_query_string(options.query_params);

            while(true){
                CurlHandle curl;
                std::string buffer;
                std::map<std::string,std::string> header_map;

                curl_easy_setopt(curl.get(), CURLOPT_URL, url.c_str());
                curl_easy_setopt(curl.get(), CURLOPT_USERAGENT, options.user_agent.c_str());
                curl_easy_setopt(curl.get(), CURLOPT_TIMEOUT, options.timeout_seconds);
                curl_easy_setopt(curl.get(), CURLOPT_WRITEFUNCTION, write_callback);
                curl_easy_setopt(curl.get(), CURLOPT_WRITEDATA, &buffer);
                curl_easy_setopt(curl.get(), CURLOPT_HEADERFUNCTION, header_callback);
                curl_easy_setopt(curl.get(), CURLOPT_HEADERDATA, &header_map);

                if(options.follow_redirects)
                    curl_easy_setopt(curl.get(), CURLOPT_FOLLOWLOCATION, 1L);
                curl_easy_setopt(curl.get(), CURLOPT_MAXREDIRS, options.max_redirects);

                struct curl_slist* curl_headers = nullptr;
                for(const auto& [k,v] : options.headers){
                    std::string header = k+": "+v;
                    curl_headers = curl_slist_append(curl_headers, header.c_str());
                }
                if(curl_headers)
                    curl_easy_setopt(curl.get(), CURLOPT_HTTPHEADER, curl_headers);

                set_method(curl.get(), options.method);

                if(options.body)
                    curl_easy_setopt(curl.get(), CURLOPT_POSTFIELDS, options.body->c_str());

                CURLcode res = curl_easy_perform(curl.get());
                curl_easy_getinfo(curl.get(), CURLINFO_RESPONSE_CODE, &response.status_code);

                if(curl_headers) curl_slist_free_all(curl_headers);

                response.body = std::move(buffer);
                response.headers = std::move(header_map);

                if(res == CURLE_OK || attempt >= options.retry_count) break;
                std::this_thread::sleep_for(options.retry_delay*(1<<attempt));
                ++attempt;
            }

            cb(response);
            curl_global_cleanup();
        }).detach();
    }

    void multi_request_async(const std::vector<RequestOptions>& requests, Callback cb){
        for(const auto& req : requests){
            request_async(req, cb);
        }
    }

    HttpResponse request_sync(const RequestOptions& options){
        std::promise<HttpResponse> prom;
        std::future<HttpResponse> fut = prom.get_future();
        request_async(options, [&prom](HttpResponse resp){
            prom.set_value(resp);
        });
        return fut.get(); // blocking until async completes
    }

}
