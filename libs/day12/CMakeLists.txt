add_library(day12 INTERFACE)
target_sources(day12 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2025/day12.hpp)
target_include_directories(day12 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day12
    INTERFACE
        core
        inputs
)
