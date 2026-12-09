add_library(day10 INTERFACE)
target_sources(day10 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2025/day10.hpp)
target_include_directories(day10 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day10
    INTERFACE
        core
        inputs
)
