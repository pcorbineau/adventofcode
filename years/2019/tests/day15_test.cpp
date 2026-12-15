#include <aoc/assert.hpp>
#include <aoc2019/day15.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day15;

AOC_STATIC_ASSERT(oxygen_distance(parse_grid(tests::map)) == tests::expected_result_p1);
AOC_STATIC_ASSERT(fill_minutes(parse_grid(tests::map)) == tests::expected_result_p2);

TEST_CASE("day15 : example 1", "[day15]") {
    CHECK(oxygen_distance(parse_grid(tests::map)) == tests::expected_result_p1);
}
TEST_CASE("day15 : example 2", "[day15]") {
    CHECK(fill_minutes(parse_grid(tests::map)) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day15 : puzzle input", "[day15][input]") {
    CHECK(part1(inputs::day15) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day15) == tests::puzzle_expected_p2);
}
