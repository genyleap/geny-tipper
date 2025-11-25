# Enable colored messages and log context
set(CMAKE_MESSAGE_CONTEXT Curl)
cmake_policy(SET CMP0140 NEW)

# Fetch and build libcurl
message(STATUS "Fetching and building curl...")
FetchContent_Declare(
        curl
        GIT_REPOSITORY https://github.com/curl/curl.git
        GIT_TAG curl-8_10_1
        GIT_PROGRESS TRUE
        GIT_SHALLOW FALSE
)
# Platform-specific settings
set(BUILD_SHARED_LIBS ON CACHE BOOL "Build shared libraries")
set(CURL_USE_OPENSSL ON CACHE BOOL "Enable OpenSSL for HTTPS")
set(CURL_USE_SECURE_TRANSPORT OFF CACHE BOOL "Disable SecureTransport")
set(CURL_DISABLE_TESTS ON CACHE BOOL "Disable curl tests")
set(BUILD_CURL_EXE OFF CACHE BOOL "Do not build curl executable")
if(WIN32)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON CACHE BOOL "Export all symbols for DLL")
endif()
# Disable non-essential features for compatibility
set(CURL_DISABLE_FTP ON CACHE BOOL "Disable FTP")
set(CURL_DISABLE_LDAP ON CACHE BOOL "Disable LDAP")
set(CURL_DISABLE_TELNET ON CACHE BOOL "Disable Telnet")
set(CURL_DISABLE_DICT ON CACHE BOOL "Disable DICT")
set(CURL_DISABLE_FILE ON CACHE BOOL "Disable FILE")
set(CURL_DISABLE_TFTP ON CACHE BOOL "Disable TFTP")
set(CURL_DISABLE_RTSP ON CACHE BOOL "Disable RTSP")
set(CURL_DISABLE_POP3 ON CACHE BOOL "Disable POP3")
set(CURL_DISABLE_IMAP ON CACHE BOOL "Disable IMAP")
set(CURL_DISABLE_SMB ON CACHE BOOL "Disable SMB")
set(CURL_DISABLE_SMTP ON CACHE BOOL "Disable SMTP")
set(CURL_DISABLE_GOPHER ON CACHE BOOL "Disable Gopher")

# Make curl available
message(STATUS "Configuring curl...")
FetchContent_MakeAvailable(curl)
message(STATUS "curl configured successfully")

# Set variables for project use
set(Curl_INCLUDE_DIRS ${curl_SOURCE_DIR}/include)
set(Curl_LIBRARIES "$<TARGET_FILE:libcurl>")
set(Curl_EXTERNAL libcurl)