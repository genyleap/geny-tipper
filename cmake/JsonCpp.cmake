# Enable colored messages and log context
set(CMAKE_MESSAGE_CONTEXT JsonCpp)
cmake_policy(SET CMP0140 NEW)

set(JSON_DESCRIPTION "A C++ library for interacting with JSON.")
option(USE_JSON ${JSON_DESCRIPTION} TRUE)

# Fetch and build jsoncpp
message(STATUS "Fetching and building jsoncpp...")
FetchContent_Declare(
        jsoncpp
        GIT_REPOSITORY https://github.com/open-source-parsers/jsoncpp.git
        GIT_TAG 1.9.5
        GIT_PROGRESS TRUE
        GIT_SHALLOW FALSE
)
# Platform-specific settings
set(USE_JSONCPP ON CACHE BOOL "Enable jsoncpp module")
set(JSONCPP_WITH_POST_BUILD_UNITTEST OFF CACHE BOOL "Disable jsoncpp post-build tests")
set(BUILD_SHARED_LIBS ON CACHE BOOL "Build shared libraries")
if(WIN32)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON CACHE BOOL "Export all symbols for DLL")
endif()

# Make jsoncpp available
message(STATUS "Configuring jsoncpp...")
FetchContent_MakeAvailable(jsoncpp)
message(STATUS "jsoncpp configured successfully")

# Set variables for project use
set(LIB_DEFINES USE_JSONCPP)
set(JsonCpp_INCLUDE_DIRS ${jsoncpp_SOURCE_DIR}/include)
set(JsonCpp_LIBRARIES "$<TARGET_FILE:jsoncpp_lib>")
set(JsonCpp_EXTERNAL jsoncpp_lib)