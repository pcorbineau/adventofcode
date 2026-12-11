#include <aoc/assert.hpp>
#include <aoc2016/day13.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day13;

AOC_STATIC_ASSERT_HEAVY(
    steps_to(
        tests::input,
        tests::target
    )
    == tests::expected_result_p1
);

TEST_CASE("day13 : example 1", "[day13]") {
    CHECK(steps_to(tests::input, tests::target) == tests::expected_result_p1);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day13 : puzzle part1", "[day13][input]") {
    CHECK(part1(inputs::day13) == tests::puzzle_expected_p1);
}
TEST_CASE("day13 : puzzle part2", "[day13][input]") {
    CHECK(part2(inputs::day13) == tests::puzzle_expected_p2);
}
