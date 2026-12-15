#include <aoc/assert.hpp>
#include <aoc2016/day22.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day22;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day22 : example 1", "[day22]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day22 : example 2", "[day22]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day22 : puzzle part1", "[day22][input]") {
    CHECK(part1(inputs::day22) == tests::puzzle_expected_p1);
}
TEST_CASE("day22 : puzzle part2", "[day22][input]") {
    CHECK(part2(inputs::day22) == tests::puzzle_expected_p2);
}
