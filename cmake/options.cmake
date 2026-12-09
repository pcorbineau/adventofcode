# C++ standard and warnings shared by every year (propagated to dependent targets)
add_library(aoc-options INTERFACE)
target_compile_features(aoc-options INTERFACE cxx_std_23)

if(MSVC)
    # MSVC and clang-cl use the MSVC-style command line
    target_compile_options(
        aoc-options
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
        aoc-options
        INTERFACE
            -Wall
            -Wextra
            -Wpedantic
            -Werror
            -Wshadow
            -Wconversion
    )
endif()
