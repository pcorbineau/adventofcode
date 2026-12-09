cmake_minimum_required(VERSION 3.23)

project(adventofcode LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)
enable_testing()

find_package(Catch2 CONFIG REQUIRED)
include(Catch)

include(cmake/options.cmake)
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
