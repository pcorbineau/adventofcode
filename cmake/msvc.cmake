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
