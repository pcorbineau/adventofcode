add_executable(aoc2025 main.cpp)
target_link_libraries(aoc2025 PRIVATE days)
target_compile_definitions(aoc2025 PRIVATE AOC_INPUTS_DIR="${CMAKE_BINARY_DIR}/inputs/2025")
