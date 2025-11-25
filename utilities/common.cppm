export module cell.common;

// STL imports
import <string>;
import <array>;
import <string_view>;
import <memory>;
import <optional>;
import <cstdio>;
import <algorithm>;

// Cell internal module imports
import cell.utilities.preprocessor;
import cell.utilities.types;

export namespace CONSTANTS {
    // Replace macros with constexpr values
    inline constexpr auto CELL_LANGUAGE_SPEC = "language-spec";
    inline constexpr auto CELL_LANGS = "langs";
    inline constexpr auto CELL_DEFAULT_LANG = "default_lang";

    consteval std::string_view current_year() {
        constexpr std::string_view date = __DATE__; // "Jun 25 2025"
        return date.substr(date.size() - 4);
    }

    inline constexpr std::string_view COPYRIGHT_PREFIX = "Copyright © ";
    inline constexpr std::string_view COPYRIGHT_SUFFIX = " Genyleap";

    template <size_t N>
    consteval auto make_copyright_impl(const std::string_view& year) {
        std::array<char, N> result{};

        size_t pos = 0;
        for (char c : COPYRIGHT_PREFIX)
            result[pos++] = c;
        for (char c : year)
            result[pos++] = c;
        for (char c : COPYRIGHT_SUFFIX)
            result[pos++] = c;

        result[pos] = '\0';

        return result;
    }

    inline constexpr auto CELL_COPYRIGHT = []() {
        constexpr auto year = current_year();
        constexpr size_t total_size = COPYRIGHT_PREFIX.size() + year.size() + COPYRIGHT_SUFFIX.size() + 1;
        return make_copyright_impl<total_size>(year);
    }();

    inline constexpr auto _cell_null_str = "";
    inline constexpr auto _cell_space = " ";
    inline constexpr int _cell_zero = 0;
    inline constexpr int _cell_exit = 0;
    inline constexpr int _cell_one = 1;
    inline constexpr auto _cell_newline = "\n";
    inline constexpr char _cell_null_character = '\0';

    // These are compiler built-ins, wrap in functions if needed
    consteval int _cell_compiler_counter() { return __COUNTER__; }
    consteval int _cell_compiler_line()    { return __LINE__; }
    consteval auto _cell_compiler_file()   { return __FILE__; }
    consteval auto _cell_compiler_function() { return __FUNCTION__; }
    consteval auto _cell_compiler_pretty_function() { return __PRETTY_FUNCTION__; }
    consteval auto _cell_compiled_date()   { return __DATE__; }
    consteval auto _cell_compiler_time()   { return __TIME__; }

    inline constexpr auto _cell_charset = "utf-8";
    inline constexpr auto _cell_unknown = "unknown";
}

export namespace Cell {

    struct LANGUAGE_SHEET final {
        static constexpr auto GLOBAL = "global";
        static constexpr auto EXCEPTION = "exceptions";
    };

    struct CONFIG final {
        static constexpr std::string_view FRAMEWORK_CONFIG_FILE = "config.json";
        static constexpr std::string_view SYSTEM_CONFIG_FILE = "config/system-config.json";
        static constexpr std::string_view SYSTEM_TRANSLATOR_CONFIG_FILE = "config/globalization-config.json";
        static constexpr std::string_view SYSTEM_CUSTOM_FILE = "config/custom-setting.json";
        static constexpr std::string_view SYSTEM_DATABASE_FILE = "config/system-database.json";
        static constexpr std::string_view SYSTEM_INTERFACE_FILE = "config/system-interface.json";
        static constexpr std::string_view SYSTEM_MODULES_FOLDER = "modules/";
        static constexpr std::string_view SYSTEM_PLUGINS_FOLDER = "plugins/";
        static constexpr std::string_view SYSTEM_TABLES_PREFIX = "teg_";
        static constexpr std::string_view SYSTEM_TABLES_VALUE_STRUCT = "_l";
        static constexpr std::string_view SYSTEM_TABLES_TABLE_UNICODE = "utf-8";
        static constexpr std::string_view SYSTEM_TABLES_COOKIE_PREFIX = "cell_";
        static constexpr std::string_view TRANSLATION_FILE = "translations/contents.json";
        static constexpr std::string_view MODULE_FILE_SUFFIX = ".tegx";
        static constexpr std::string_view PLUGIN_FILE_SUFFIX = ".plugin";
        static constexpr std::string_view OFFICIAL_WEB_API_URL = "https://cell.genyleap.com";
        static constexpr std::string_view OFFICIAL_WEB = "http://genyleap.com";
        static constexpr std::string_view OFFICIAL_EMAIL = "info@genyleap.com";
    };

    struct STATICS final {
        static constexpr std::string_view INDEX_PATH = "{}";
        static constexpr std::string_view INDEX_PATH_SCOPE = "";
        static constexpr std::string_view ADMIN_PATH = "dashboard";
        static constexpr std::string_view ADMIN_PATH_SCOPE = "dashboard/";
        static constexpr std::string_view INSTALL_PATH = "install";
        static constexpr std::string_view INSTALL_PATH_SCOPE = "install/";
        static constexpr std::string_view INSTALL_INIT_PATH = "install/init";
        static constexpr std::string_view INSTALL_INIT_PATH_SCOPE = "install/init/";
        static constexpr std::string_view INSTALL_DATABASE_PATH = "install/database";
        static constexpr std::string_view INSTALL_DATABASE_PATH_SCOPE = "install/database/";
        static constexpr std::string_view INSTALL_FINALIZE_PATH = "install/finalize";
        static constexpr std::string_view INSTALL_FINALIZE_PATH_SCOPE = "install/finalize/";
        static constexpr std::string_view INSTALL_COMPLETE_PATH = "install/complete";
        static constexpr std::string_view INSTALL_COMPLETE_PATH_SCOPE = "install/complete/";
    };

    // Memory helpers
    template<typename T>
    using Scope = std::unique_ptr<T>;

    template<typename T, typename... Args>
    constexpr Scope<T> CreateScope(Args&&... args) {
        return std::make_unique<T>(std::forward<Args>(args)...);
    }

    template<typename T>
    using Ref = std::shared_ptr<T>;

    template<typename T, typename... Args>
    constexpr Ref<T> CreateForwardRef(Args&&... args) {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }

    struct NonCopyable {
        NonCopyable() = default;
        NonCopyable(const NonCopyable&) = delete;
        NonCopyable& operator=(const NonCopyable&) = delete;
    };

    struct NonMovable {
        NonMovable() = default;
        NonMovable(NonMovable&&) = delete;
        NonMovable& operator=(NonMovable&&) = delete;
    };

    struct NonMovableOrCopyable : private NonCopyable, NonMovable {
        NonMovableOrCopyable() = default;
    };
}
