#include <aoc/assert.hpp>
#include <aoc2016/day10.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day10;

AOC_STATIC_ASSERT_HEAVY(
    bot_comparing(
        tests::input,
        2,
        5
    )
    == tests::expected_result_p1
);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day10 : example 1", "[day10]") {
    CHECK(bot_comparing(tests::input, 2, 5) == tests::expected_result_p1);
}
TEST_CASE("day10 : example 2", "[day10]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day10 : puzzle part1", "[day10][input]") {
    CHECK(part1(inputs::day10) == tests::puzzle_expected_p1);
}
TEST_CASE("day10 : puzzle part2", "[day10][input]") {
    CHECK(part2(inputs::day10) == tests::puzzle_expected_p2);
}
