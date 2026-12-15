#include <aoc/assert.hpp>
#include <aoc2016/day11.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day11;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);

TEST_CASE("day11 : example 1", "[day11]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day11 : puzzle part1", "[day11][input]") {
    CHECK(part1(inputs::day11) == tests::puzzle_expected_p1);
}
TEST_CASE("day11 : puzzle part2", "[day11][input]") {
    CHECK(part2(inputs::day11) == tests::puzzle_expected_p2);
}
