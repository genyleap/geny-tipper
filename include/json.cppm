module;
#include <string>
#include <sstream>
#include <stdexcept>
#include <vector>

#if defined(USE_JSONCPP)
#include <json/json.h>
#elif defined(USE_NLOHMANN_JSON)
#include <nlohmann/json.hpp>
#elif defined(USE_BOOST_JSON)
#include <boost/json.hpp>
#else
#error "No JSON backend defined. Define USE_JSONCPP, USE_NLOHMANN_JSON, or USE_BOOST_JSON."
#endif

export module cell.utility.json;

export namespace json {

#if defined(USE_JSONCPP)

using value = Json::Value;

inline value create_value() { return value(); }

inline bool parse_from_stream(std::istream& is, value& out, std::string* error=nullptr) {
    Json::CharReaderBuilder builder;
    return Json::parseFromStream(builder, is, &out, error);
}

inline std::string write_string(const value& v) {
    Json::StreamWriterBuilder builder;
    return Json::writeString(builder, v);
}

inline std::string get_string(const value& v) { return v.asString(); }
inline int get_int(const value& v) { return v.asInt(); }
inline int get_double(const value& v) { return v.asDouble(); }
inline uint64_t get_uint64(const value& v) { return v.asUInt64(); }

inline value& array_at(value& arr, size_t i) { return arr[static_cast<Json::ArrayIndex>(i)]; }
inline const value& array_at(const value& arr, size_t i) { return arr[static_cast<Json::ArrayIndex>(i)]; }
inline size_t array_size(const value& arr) { return arr.size(); }

#elif defined(USE_NLOHMANN_JSON)

using value = nlohmann::json;

inline value create_value() { return value(); }

inline bool parse_from_stream(std::istream& is, value& out, std::string* error=nullptr) {
    try {
        out = value::parse(is);
        return true;
    } catch(const std::exception& e) {
        if(error) *error = e.what();
        return false;
    }
}

inline std::string write_string(const value& v) { return v.dump(); }

inline std::string get_string(const value& v) { return v.get<std::string>(); }
inline int get_int(const value& v) { return v.get<int>(); }
inline uint64_t get_uint64(const value& v) { return v.get<uint64_t>(); }

inline value& array_at(value& arr, size_t i) { return arr.at(i); }
inline const value& array_at(const value& arr, size_t i) { return arr.at(i); }
inline size_t array_size(const value& arr) { return arr.size(); }

#elif defined(USE_BOOST_JSON)

using value = boost::json::value;

inline value create_value() { return value{}; }

inline bool parse_from_stream(std::istream& is, value& out, std::string* error=nullptr) {
    try {
        std::stringstream ss;
        ss << is.rdbuf();
        out = boost::json::parse(ss.str());
        return true;
    } catch(const std::exception& e) {
        if(error) *error = e.what();
        return false;
    }
}

inline std::string write_string(const value& v) { return boost::json::serialize(v); }

inline std::string get_string(const value& v) {
    if(v.is_string()) return v.as_string().c_str();
    throw std::runtime_error("value is not a string");
}
inline int get_int(const value& v) { return static_cast<int>(v.as_int64()); }
inline uint64_t get_uint64(const value& v) { return static_cast<uint64_t>(v.as_int64()); }

inline value& array_at(value& arr, size_t i) { return arr.as_array()[i]; }
inline const value& array_at(const value& arr, size_t i) { return arr.as_array()[i]; }
inline size_t array_size(const value& arr) { return arr.as_array().size(); }

#endif

} // namespace json
