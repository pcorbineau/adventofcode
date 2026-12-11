#include <aoc/assert.hpp>
#include <aoc2018/day03.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day03;

AOC_STATIC_ASSERT_HEAVY(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day03 : part1", "[day03]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day03 : part2", "[day03]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day03 : puzzle input", "[day03][input]") {
    CHECK(part1(inputs::day03) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day03) == tests::puzzle_expected_p2);
}
