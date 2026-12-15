#include <aoc/assert.hpp>
#include <aoc2019/day10.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day10;

AOC_STATIC_ASSERT(part1(tests::small_input) == tests::small_expected_p1);

TEST_CASE("day10 : example 1", "[day10]") {
    CHECK(part1(tests::small_input) == tests::small_expected_p1);
}
// Exceeds constexpr limits: runtime only
TEST_CASE("day10 : example 2", "[day10]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
// Exceeds constexpr limits: runtime only
TEST_CASE("day10 : example 3", "[day10]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day10 : puzzle input", "[day10][input]") {
    CHECK(part1(inputs::day10) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day10) == tests::puzzle_expected_p2);
}
