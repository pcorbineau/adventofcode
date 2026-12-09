add_library(day01 INTERFACE)
target_sources(day01 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2026/day01.hpp)
target_include_directories(day01 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day01
    INTERFACE
        core
        inputs
)
