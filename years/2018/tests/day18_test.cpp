#include <aoc/assert.hpp>
#include <aoc2018/day18.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day18;

// Part 2 has no example
AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);

TEST_CASE("day18 : part1", "[day18]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day18 : puzzle input", "[day18][input]") {
    CHECK(part1(inputs::day18) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day18) == tests::puzzle_expected_p2);
}
