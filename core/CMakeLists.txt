# Helpers shared by every year
add_library(core INTERFACE)
file(GLOB core_headers CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/aoc/*.hpp")
target_sources(core INTERFACE ${core_headers})
target_include_directories(core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(core INTERFACE cxx_std_23)

# All warnings as errors, propagated to dependent targets

if(MSVC)
    # MSVC and clang-cl use the MSVC-style command line
    target_compile_options(
        core
        INTERFACE
            /W4
            /WX
            /permissive-
            /Zc:__cplusplus
            /Zc:preprocessor
            /utf-8
            /EHsc
            /bigobj
    )
else()
    target_compile_options(
        core
        INTERFACE
            -Wall
            -Wextra
            -Wpedantic
            -Werror
            -Wshadow
            -Wconversion
    )
endif()
