#include <aoc/assert.hpp>
#include <aoc2018/day16.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day16;

// Part 2 has no example
AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);

TEST_CASE("day16 : part1", "[day16]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day16 : puzzle input", "[day16][input]") {
    CHECK(part1(inputs::day16) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day16) == tests::puzzle_expected_p2);
}
