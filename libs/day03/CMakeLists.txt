add_library(day03 INTERFACE)
target_sources(day03 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2025/day03.hpp)
target_include_directories(day03 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day03
    INTERFACE
        core
        inputs
)
