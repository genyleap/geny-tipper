cmake_minimum_required(VERSION 3.31)
project(Cell LANGUAGES CXX)

# Global compiler settings
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enforce Ninja generator
#if(NOT CMAKE_GENERATOR MATCHES "Ninja")
#    message(FATAL_ERROR "This project requires the Ninja generator. Use -G Ninja")
#endif()

# Enable C++ module support
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fmodules -fprebuilt-module-path=${CMAKE_BINARY_DIR}")

# Define build type
set(BUILD_TYPE "EXECUTE" CACHE STRING "Build type: STATIC, SHARED, or EXECUTE")
set_property(CACHE BUILD_TYPE PROPERTY STRINGS "STATIC" "SHARED" "EXECUTE")

# Set output directories
set(DEV_OUTPUT_LIB_DIR "${CMAKE_BINARY_DIR}/lib")
set(DEV_OUTPUT_BIN_DIR "${CMAKE_BINARY_DIR}/bin")
file(MAKE_DIRECTORY ${DEV_OUTPUT_LIB_DIR} ${DEV_OUTPUT_BIN_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${DEV_OUTPUT_LIB_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${DEV_OUTPUT_BIN_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${DEV_OUTPUT_LIB_DIR})

# Platform-specific library extensions
if(WIN32)
    set(SHARED_LIB_EXT ".*\\.dll$")
    set(STATIC_LIB_EXT ".*\\.lib$")
elseif(APPLE)
    set(SHARED_LIB_EXT ".*\\.dylib$")
    set(STATIC_LIB_EXT ".*\\.a$")
else()
    set(SHARED_LIB_EXT ".*\\.so$")
    set(STATIC_LIB_EXT ".*\\.a$")
endif()

# Add custom CMake modules path
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

# Enable FetchContent
include(FetchContent)

# Load dependencies
include(Packages)

# Aggregate dependency includes and libraries
set(LIB_TARGET_INCLUDE_DIRECTORIES "")
set(LIB_TARGET_LINK_LIBRARIES "")
set(LIB_TARGET_DEPENDENCIES "")
foreach(dep ${PROJECT_DEPENDENCIES})
    list(APPEND LIB_TARGET_INCLUDE_DIRECTORIES ${${dep}_INCLUDE_DIRS})
    list(APPEND LIB_TARGET_LINK_LIBRARIES ${${dep}_LIBRARIES})
    if(${dep}_EXTERNAL)
        list(APPEND LIB_TARGET_DEPENDENCIES ${${dep}_EXTERNAL})
    endif()
endforeach()

# Target build logic
if(BUILD_TYPE STREQUAL "STATIC")
    add_library(MyCppLib STATIC)
    target_sources(MyCppLib
            PUBLIC
            FILE_SET cxx_modules TYPE CXX_MODULES FILES
            include/json.cppm
            include/farcaster.cppm
            include/project-config.cppm
            utilities/types.cppm
            utilities/preprocessor.cppm
            utilities/common.cppm
    )
    target_include_directories(MyCppLib PUBLIC ${LIB_TARGET_INCLUDE_DIRECTORIES})
    target_link_libraries(MyCppLib PUBLIC ${LIB_TARGET_LINK_LIBRARIES})
    if(LIB_TARGET_DEPENDENCIES)
        add_dependencies(MyCppLib ${LIB_TARGET_DEPENDENCIES})
    endif()
    # Copy shared dependencies at build time
    foreach(dep ${PROJECT_DEPENDENCIES})
        list(FIND DEP_LIBRARY_PREFIXES "${dep}" dep_index)
        list(GET DEP_LIBRARY_PREFIXES ${dep_index} dep_prefix)
        string(REGEX REPLACE "^[^:]+:" "" dep_prefix "${dep_prefix}")
        add_custom_command(TARGET MyCppLib POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${${dep}_LIBRARIES}"
                "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}"
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_LINKER_FILE_DIR:${${dep}_EXTERNAL}>/lib${dep_prefix}*"
                "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/"
                COMMENT "Copying ${dep} shared libraries and versioned files to lib/"
        )
    endforeach()

elseif(BUILD_TYPE STREQUAL "SHARED")
    add_library(MyCppLib SHARED)
    target_sources(MyCppLib
            PUBLIC
            FILE_SET cxx_modules TYPE CXX_MODULES FILES
            include/json.cppm
            include/zlib.cppm
            include/project-config.cppm
            include/modules/network/curl.cppm
            include/farcaster.cppm
            utilities/types.cppm
            utilities/preprocessor.cppm
            utilities/common.cppm
    )
    target_include_directories(MyCppLib PUBLIC ${LIB_TARGET_INCLUDE_DIRECTORIES})
    target_link_libraries(MyCppLib PUBLIC ${LIB_TARGET_LINK_LIBRARIES})
    if(LIB_TARGET_DEPENDENCIES)
        add_dependencies(MyCppLib ${LIB_TARGET_DEPENDENCIES})
    endif()
    if(APPLE)
        set_target_properties(MyCppLib PROPERTIES
                INSTALL_RPATH "@executable_path/../lib"
                BUILD_WITH_INSTALL_RPATH TRUE
        )
    elseif(NOT WIN32)
        set_target_properties(MyCppLib PROPERTIES
                INSTALL_RPATH "$ORIGIN/../lib"
                BUILD_WITH_INSTALL_RPATH TRUE
        )
    endif()
    # Copy shared dependencies at build time
    foreach(dep ${PROJECT_DEPENDENCIES})
        list(FIND DEP_LIBRARY_PREFIXES "${dep}" dep_index)
        list(GET DEP_LIBRARY_PREFIXES ${dep_index} dep_prefix)
        string(REGEX REPLACE "^[^:]+:" "" dep_prefix "${dep_prefix}")
        add_custom_command(TARGET MyCppLib POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${${dep}_LIBRARIES}"
                "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}"
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_LINKER_FILE_DIR:${${dep}_EXTERNAL}>/lib${dep_prefix}*"
                "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/"
                COMMENT "Copying ${dep} shared libraries and versioned files to lib/"
        )
    endforeach()

elseif(BUILD_TYPE STREQUAL "EXECUTE")
    add_library(MyCppLibObjects OBJECT)
    target_sources(MyCppLibObjects
            PUBLIC
            FILE_SET cxx_modules TYPE CXX_MODULES FILES
            include/json.cppm
            include/zlib.cppm
            include/project-config.cppm
            include/modules/network/curl.cppm
            utilities/types.cppm
            include/farcaster.cppm
            utilities/preprocessor.cppm
            utilities/common.cppm
    )
    target_include_directories(MyCppLibObjects PUBLIC ${LIB_TARGET_INCLUDE_DIRECTORIES})
    target_link_libraries(MyCppLibObjects PUBLIC ${LIB_TARGET_LINK_LIBRARIES})
    if(LIB_TARGET_DEPENDENCIES)
        add_dependencies(MyCppLibObjects ${LIB_TARGET_DEPENDENCIES})
    endif()

    add_executable(${CMAKE_PROJECT_NAME} src/main.cpp)

    target_compile_definitions(MyCppLibObjects PUBLIC  ${LIB_DEFINES})

    target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE MyCppLibObjects ${LIB_TARGET_LINK_LIBRARIES})
    target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ${LIB_TARGET_INCLUDE_DIRECTORIES})
    if(APPLE)
        set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES
                INSTALL_RPATH "@executable_path/../lib"
                BUILD_WITH_INSTALL_RPATH TRUE
        )
    elseif(NOT WIN32)
        set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES
                INSTALL_RPATH "$ORIGIN/../lib"
                BUILD_WITH_INSTALL_RPATH TRUE
        )
    endif()
    # Copy shared dependencies at build time
    foreach(dep ${PROJECT_DEPENDENCIES})
        list(FIND DEP_LIBRARY_PREFIXES "${dep}" dep_index)
        list(GET DEP_LIBRARY_PREFIXES ${dep_index} dep_prefix)
        string(REGEX REPLACE "^[^:]+:" "" dep_prefix "${dep_prefix}")
        add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${${dep}_LIBRARIES}"
                "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/"
                COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}"
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_LINKER_FILE_DIR:${${dep}_EXTERNAL}>/lib${dep_prefix}*"
                "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/"
                COMMENT "Copying ${dep} shared libraries and versioned files to lib/"
        )
    endforeach()

else()
    message(FATAL_ERROR "Invalid BUILD_TYPE: ${BUILD_TYPE}. Must be STATIC, SHARED, or EXECUTE.")
endif()

# Packaging configuration
set(CPACK_PACKAGE_NAME "Cell")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_DESCRIPTION "A modern C++ project using modules and dependencies")
set(CPACK_GENERATOR "ZIP;TGZ")
include(CPack)