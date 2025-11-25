# List of dependency modules
set(PROJECT_DEPENDENCIES JsonCpp Zlib Curl)

# Load dependency modules
foreach(dep ${PROJECT_DEPENDENCIES})
    include(${dep})
endforeach()

set(DEP_LIBRARY_PREFIXES
        JsonCpp:jsoncpp
        Zlib:z
        Curl:curl
)