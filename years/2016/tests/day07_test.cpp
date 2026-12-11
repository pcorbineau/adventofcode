#include <aoc/assert.hpp>
#include <aoc2016/day07.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day07;

AOC_STATIC_ASSERT_HEAVY(part1(tests::input_p1) == tests::expected_result_p1);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input_p2) == tests::expected_result_p2);

TEST_CASE("day07 : example 1", "[day07]") {
    CHECK(part1(tests::input_p1) == tests::expected_result_p1);
}
TEST_CASE("day07 : example 2", "[day07]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day07 : puzzle part1", "[day07][input]") {
    CHECK(part1(inputs::day07) == tests::puzzle_expected_p1);
}
TEST_CASE("day07 : puzzle part2", "[day07][input]") {
    CHECK(part2(inputs::day07) == tests::puzzle_expected_p2);
}
