cmake_minimum_required(VERSION 3.23)

project(aoc2026 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)
enable_testing()

add_subdirectory(libs)
add_subdirectory(app)

include(cmake/format.cmake)
include(cmake/static_analysis.cmake)
