add_library(day11 INTERFACE)
target_sources(day11 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2025/day11.hpp)
target_include_directories(day11 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day11
    INTERFACE
        core
        inputs
)
