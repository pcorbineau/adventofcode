add_executable(aoc2026 main.cpp)
target_link_libraries(aoc2026 PRIVATE days)
target_compile_definitions(aoc2026 PRIVATE AOC_INPUTS_DIR="${CMAKE_BINARY_DIR}/inputs/2026")
