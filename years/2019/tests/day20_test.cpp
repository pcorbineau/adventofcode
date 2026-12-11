#include <aoc/assert.hpp>
#include <aoc2019/day20.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day20;

AOC_STATIC_ASSERT_HEAVY(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day20 : example 1", "[day20]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day20 : example 2", "[day20]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day20 : puzzle input", "[day20][input]") {
    CHECK(part1(inputs::day20) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day20) == tests::puzzle_expected_p2);
}
