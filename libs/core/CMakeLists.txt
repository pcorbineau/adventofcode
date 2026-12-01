add_library(core INTERFACE)
target_compile_features(core INTERFACE cxx_std_23)
target_sources(
    core
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2026/core.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/include/aoc2026/types.hpp
)
target_include_directories(core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

#enable all warnings and treat them as errors (propagate to dependent targets)
target_compile_options(
    core
    INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
        -Wshadow
        -Wconversion
)
