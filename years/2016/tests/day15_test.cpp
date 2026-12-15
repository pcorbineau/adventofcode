#include <aoc/assert.hpp>
#include <aoc2016/day15.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day15;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);

TEST_CASE("day15 : example 1", "[day15]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day15 : puzzle part1", "[day15][input]") {
    CHECK(part1(inputs::day15) == tests::puzzle_expected_p1);
}
TEST_CASE("day15 : puzzle part2", "[day15][input]") {
    CHECK(part2(inputs::day15) == tests::puzzle_expected_p2);
}
