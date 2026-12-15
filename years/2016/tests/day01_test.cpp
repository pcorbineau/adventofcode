#include <aoc/assert.hpp>
#include <aoc2016/day01.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day01;

AOC_STATIC_ASSERT(part1(tests::input_p1) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input_p2) == tests::expected_result_p2);

TEST_CASE("day01 : example 1", "[day01]") {
    CHECK(part1(tests::input_p1) == tests::expected_result_p1);
}
TEST_CASE("day01 : example 2", "[day01]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day01 : puzzle part1", "[day01][input]") {
    CHECK(part1(inputs::day01) == tests::puzzle_expected_p1);
}
TEST_CASE("day01 : puzzle part2", "[day01][input]") {
    CHECK(part2(inputs::day01) == tests::puzzle_expected_p2);
}
