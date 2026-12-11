# Keep windows.h from defining min/max macros and from pulling in unused APIs
set(AOC_COMPILE_DEFINITIONS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

# MSVC and clang-cl use the MSVC-style command line
set(AOC_COMPILE_OPTIONS
    /EHsc
    /W4
    /WX
    /bigobj
    /permissive-
    /utf-8
    /Zc:__cplusplus
    /Zc:preprocessor
)
