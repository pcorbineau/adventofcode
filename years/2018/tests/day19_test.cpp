#include <aoc/assert.hpp>
#include <aoc2018/day19.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day19;

// Part 2 has no example
AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);

TEST_CASE("day19 : part1", "[day19]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}

TEST_CASE("day19 : puzzle input", "[day19][input]") {
    CHECK(part1(inputs::day19) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day19) == tests::puzzle_expected_p2);
}
