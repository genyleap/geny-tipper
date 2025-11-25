# Enable colored messages and log context
set(CMAKE_MESSAGE_CONTEXT Zlib)
cmake_policy(SET CMP0140 NEW)

# Fetch and build zlib
message(STATUS "Fetching and building zlib...")
FetchContent_Declare(
        zlib
        GIT_REPOSITORY https://github.com/madler/zlib.git
        GIT_TAG v1.3.1
        GIT_PROGRESS TRUE
        GIT_SHALLOW TRUE
)
# Platform-specific settings
set(BUILD_SHARED_LIBS ON CACHE BOOL "Build shared libraries")
if(WIN32)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON CACHE BOOL "Export all symbols for DLL")
endif()

# Make zlib available
message(STATUS "Configuring zlib...")
FetchContent_MakeAvailable(zlib)
message(STATUS "zlib configured successfully")

# Set variables for project use
set(Zlib_INCLUDE_DIRS ${zlib_SOURCE_DIR} ${zlib_BINARY_DIR})
set(Zlib_LIBRARIES "$<TARGET_FILE:zlib>")
set(Zlib_EXTERNAL zlib)