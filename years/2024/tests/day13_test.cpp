#include <aoc/assert.hpp>
#include <aoc2024/day13.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2024;
using namespace aoc::y2024::day13;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day13 : part1", "[day13]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day13 : part2", "[day13]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day13 : puzzle input part1", "[day13][input]") {
    CHECK(part1(inputs::day13) == tests::puzzle_expected_p1);
}
TEST_CASE("day13 : puzzle input part2", "[day13][input]") {
    CHECK(part2(inputs::day13) == tests::puzzle_expected_p2);
}
