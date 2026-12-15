cmake_minimum_required(VERSION 3.23)

# Let CMAKE_MSVC_DEBUG_INFORMATION_FORMAT choose the debug info flags (must be
# set before project(), which is when the policy takes effect)
if(POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
endif()

project(adventofcode LANGUAGES CXX)

set(AOC_SANITIZE "" CACHE STRING "Comma-separated sanitizers, e.g. address,undefined,thread")

if(AOC_SANITIZE AND MSVC)
    # MSVC only supports AddressSanitizer
    if(NOT AOC_SANITIZE STREQUAL "address")
        message(FATAL_ERROR "AOC_SANITIZE: MSVC only supports 'address'")
    endif()
    add_compile_options(/fsanitize=address)
elseif(AOC_SANITIZE)
    add_compile_options(
        -fsanitize=${AOC_SANITIZE}
        -fno-omit-frame-pointer
        -fno-sanitize-recover=all
        -g
    )
    add_link_options(-fsanitize=${AOC_SANITIZE})
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/cache.cmake)

# Compiler-specific flags, shared by every target through core
if(MSVC)
    include(cmake/msvc.cmake)
else()
    include(cmake/gnu.cmake)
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
