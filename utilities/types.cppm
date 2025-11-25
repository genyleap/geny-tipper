export module cell.utilities.types;

import <cstdint>;
import <string>;
import <vector>;
import <map>;
import <unordered_map>;
import <optional>;
import <variant>;
import <filesystem>;
import <functional>;
import <mutex>;
import <future>;
import <thread>;
import <sstream>;
import <deque>;

#ifdef USE_JSON
import <json/json.h>;
#endif
#ifdef USE_BOOST
import <boost/json.hpp>;
#endif
#ifdef USE_ZLIB
import <zlib.h>;
#endif
#ifdef USE_MYSQL_MARIADB
import <mariadb/mysql.h>;
#endif
#ifdef USE_POSTGRESQL
import <libpq-fe.h>;
#endif
#ifdef USE_SQLITE
import <sqlite3.h>;
#endif
#ifdef USE_MSSQL
import <sql.h>;
import <sqlext.h>;
#endif
#ifdef USE_ORACLE
import <occi.h>;
#endif
#ifdef USE_CURL
import <curl/curl.h>;
#endif
#ifdef _WIN32
import <Windows.h>;
import <winsock2.h>;
#else
import <sys/socket.h>;
import <arpa/inet.h>;
import <unistd.h>;
import <sys/select.h>;
import <sys/time.h>;
import <sys/types.h>;
import <sys/event.h>;
import <poll.h>;
#endif

export namespace Cell::Types {

using schar = signed char;
using uchar = unsigned char;
using ushort = unsigned short;
using uint = unsigned int;
using ulong = unsigned long;
using ullong = unsigned long long;
using ullongInt = unsigned long long int;
using llong = long long;

using s8 = std::int8_t;
using s16 = std::int16_t;
using s32 = std::int32_t;
using s64 = std::int64_t;

#ifdef USE_BOOST
using s128 = __int128;
using u128 = unsigned __int128;
#else
using s128 = __int128;
using u128 = unsigned __int128;
#endif

using fs8 = std::int_fast8_t;
using fs16 = std::int_fast16_t;
using fs32 = std::int_fast32_t;
using fs64 = std::int_fast64_t;

using ss8 = std::int_least8_t;
using ss16 = std::int_least16_t;
using ss32 = std::int_least32_t;
using ss64 = std::int_least64_t;

using smax = std::intmax_t;
using sptr = std::intptr_t;

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using fu8 = std::uint_fast8_t;
using fu16 = std::uint_fast16_t;
using fu32 = std::uint_fast32_t;
using fu64 = std::uint_fast64_t;

using su8 = std::uint_least8_t;
using su16 = std::uint_least16_t;
using su32 = std::uint_least16_t;
using su64 = std::uint_least64_t;

using f32 = float;
using f64 = double;

using b8 = bool;

using size = size_t;

using umax = std::uintmax_t;
using uptr = std::uintptr_t;

using VariantTypes = std::map<std::string, std::variant<std::string, std::string_view, int, double, bool>>;
using MapList = std::pair<std::string, std::map<std::string, std::string>>;
using MapVector = std::pair<std::string, std::vector<std::string>>;
using IteratorConfig = std::map<std::string, std::string>::iterator;
using LanguageType = std::map<std::string, std::string>;
using LanguageCodes = std::vector<std::string>;
using MetaList = std::map<std::string, std::string>;
using ResourceType = std::map<std::string, std::string>;
using MapConfig = std::map<std::string, std::string>;
using MapString = std::map<std::string, std::string>;
using PairString = std::pair<std::string, std::string>;
using SettingType = std::map<int, std::string>;
using VectorString = std::vector<std::string>;
using VectorSection = std::vector<std::string>;
using OptionalString = std::optional<std::string>;
using OptionalWString = std::optional<std::wstring>;

using HttpQueryString = std::unordered_map<std::string, std::string>;
using Headers = std::unordered_map<std::string, std::string>;
using MimeTypes = std::unordered_map<std::string, std::string>;
using StaticFiles = std::unordered_map<std::string, std::string>;

using OptionalNumeric = std::optional<int>;
using OptionalBool = std::optional<bool>;

using SettingComment = std::map<std::string, std::vector<std::string>>;
using SettingData = std::map<std::string, std::map<std::string, std::string>>;

#if defined(USE_JSON) && !defined(USE_BOOST)
namespace JsonSpace = Json;
using JSonValue = Json::Value;
using JSonParser = Json::Reader;
using OptionalJsonVal = std::optional<Json::Value>;
using JSonException = Json::Exception;
#elif defined(USE_BOOST)
namespace JsonSpace = boost::json;
using JSonValue = boost::json::value;
using JSonParser = boost::json::stream_parser;
using OptionalJsonVal = std::optional<boost::json::value>;
#endif

#if defined(USE_MYSQL_MARIADB) && defined(USE_POSTGRESQL) && defined(USE_SQLITE) && defined(USE_MSSQL) && defined(USE_ORACLE)
using SqlConnection = std::variant<MySqlPtr, PostgreSqlPtr, SqlServerPtr, OraclePtr, SqlitePtr>;
using DbConnectionQueue = std::deque<SqlConnection>;
#endif

using BigNumberVariant = std::variant<uint, u64, u128>;

namespace Fs = std::filesystem;

using TableNames = std::vector<std::string>;
using QueryType = std::vector<std::string>;
using TranslateType = std::string;

using JSonType = std::variant<std::string, std::ifstream>;

template<typename T1, typename T2> using UnorderedMap = std::unordered_map<T1, T2>;
template<typename T1, typename T2> using Map = std::map<T1, T2>;
template<typename T1, typename T2> using MultiMap = std::multimap<T1, T2>;
template<typename T1, typename T2> using UnorderedMultiMap = std::unordered_multimap<T1, T2>;
template<typename T1, typename T2> using Pair = std::pair<T1, T2>;

template<typename T> using Vector = std::vector<T>;
template<typename T> using Optional = std::optional<T>;
template<typename T> using Variant = std::variant<T>;

#ifdef USE_CURL
using CELL_CURL = CURL;
using CELL_CURLPTR = CURL*;
using SmartCurlPtr = std::unique_ptr<CURL, decltype(&curl_easy_cleanup)>;
using FunctionCurl = std::function<void(CURL*)>;
#endif

#ifdef _WIN32
using SocketType = SOCKET;
#else
using SocketType = int;
#endif

using Function = std::function<void(void)>;
using LockGuard = std::lock_guard<std::mutex>;
using FutureStringObject = std::future<std::string>;
using PromiseStringObject = std::promise<std::string>;

using Mutex = std::mutex;
using PackagedTask = std::packaged_task<void(void)>;
using MultiThreadVector = std::vector<std::thread>;
using StringStream = std::basic_stringstream<char>;
using String = std::string;
using IfStreamer = std::ifstream;
using StringStream = std::stringstream;
using RuntimeError = std::runtime_error;

using ConditionVariable = std::condition_variable;
using QueryCache = std::unordered_map<std::string, std::vector<std::vector<std::string>>>;

#define DO_NOTHING void();

} // namespace Cell::Types