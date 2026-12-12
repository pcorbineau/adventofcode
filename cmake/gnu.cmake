# GCC and Clang share these flags
set(AOC_COMPILE_DEFINITIONS "")

set(AOC_COMPILE_OPTIONS
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    -Wshadow
    -Wconversion
)

# GCC 15 on macOS warns on a valid one-past-the-end string_view pointer
if(APPLE AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    list(APPEND AOC_COMPILE_OPTIONS -Wno-array-bounds)
endif()
