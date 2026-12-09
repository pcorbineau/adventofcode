add_subdirectory(core)
add_subdirectory(inputs)
add_subdirectory(day01)
add_subdirectory(day02)
add_subdirectory(day03)
add_subdirectory(day04)
add_subdirectory(day05)
add_subdirectory(day06)
add_subdirectory(day07)
add_subdirectory(day08)
add_subdirectory(day09)
add_subdirectory(day10)
add_subdirectory(day11)
add_subdirectory(day12)

add_library(days INTERFACE)
target_sources(days INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2025/days.hpp)
target_include_directories(days INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    days
    INTERFACE
        day01
        day02
        day03
        day04
        day05
        day06
        day07
        day08
        day09
        day10
        day11
        day12
)

add_subdirectory(tests)
