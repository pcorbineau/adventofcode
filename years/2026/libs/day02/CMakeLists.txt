add_library(day02 INTERFACE)
target_sources(day02 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2026/day02.hpp)
target_include_directories(day02 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
    day02
    INTERFACE
        core
        inputs
)
