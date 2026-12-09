add_library(day09 INTERFACE)
target_sources(day09 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2025/day09.hpp)
target_include_directories(day09 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day09
    INTERFACE
        core
        inputs
)
