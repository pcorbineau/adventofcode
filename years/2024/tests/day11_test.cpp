#include <aoc2024/day11.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2024;
using namespace aoc::y2024::day11;

static_assert(part1(tests::input) == tests::expected_result_p1);
// part2 exceeds constexpr limits: runtime only

TEST_CASE("day11 : part1", "[day11]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day11 : part2", "[day11]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day11 : puzzle input part1", "[day11][input]") {
    CHECK(part1(inputs::day11) == tests::puzzle_expected_p1);
}
TEST_CASE("day11 : puzzle input part2", "[day11][input]") {
    CHECK(part2(inputs::day11) == tests::puzzle_expected_p2);
}
