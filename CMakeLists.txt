cmake_minimum_required(VERSION 3.23)

project(adventofcode LANGUAGES CXX)

option(AOC_TSAN "Build with ThreadSanitizer (use AOC_SANITIZE=thread)" OFF)
set(AOC_SANITIZE "" CACHE STRING "Comma-separated sanitizers, e.g. address,undefined,thread")

if(AOC_TSAN AND NOT AOC_SANITIZE)
    set(AOC_SANITIZE thread)
endif()

if(AOC_SANITIZE)
    add_compile_options(
        -fsanitize=${AOC_SANITIZE}
        -fno-omit-frame-pointer
        -fno-sanitize-recover=all
        -g
    )
    add_link_options(-fsanitize=${AOC_SANITIZE})
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler cache, unless a launcher is already given (e.g. by CI)
find_program(CCACHE_EXE NAMES ccache)
if(CCACHE_EXE AND NOT CMAKE_CXX_COMPILER_LAUNCHER)
    # Sloppiness needed for ccache to cache precompiled headers and their users
    set(CMAKE_CXX_COMPILER_LAUNCHER
        ${CMAKE_COMMAND}
        -E
        env
        CCACHE_SLOPPINESS=pch_defines,time_macros,include_file_mtime,include_file_ctime
        ${CCACHE_EXE}
    )
endif()

# Not include(CTest): its dashboard tool lookups slow down every configure
enable_testing()

find_package(Catch2 CONFIG REQUIRED)
include(Catch)

add_subdirectory(core)
include(cmake/years.cmake)

# Every years/<year> directory is a year of puzzles
file(
    GLOB AOC_YEARS
    LIST_DIRECTORIES true
    RELATIVE "${PROJECT_SOURCE_DIR}/years"
    "${PROJECT_SOURCE_DIR}/years/[0-9][0-9][0-9][0-9]"
)
foreach(year IN LISTS AOC_YEARS)
    aoc_add_year(${year})
endforeach()

add_subdirectory(app)

include(cmake/format.cmake)
include(cmake/static_analysis.cmake)
