#include <aoc/assert.hpp>
#include <aoc2016/day02.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day02;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day02 : example 1", "[day02]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day02 : example 2", "[day02]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day02 : puzzle part1", "[day02][input]") {
    CHECK(part1(inputs::day02) == tests::puzzle_expected_p1);
}
TEST_CASE("day02 : puzzle part2", "[day02][input]") {
    CHECK(part2(inputs::day02) == tests::puzzle_expected_p2);
}
