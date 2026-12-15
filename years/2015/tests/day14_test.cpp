#include <aoc/assert.hpp>
#include <aoc2015/day14.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day14;

AOC_STATIC_ASSERT(
    winning_distance(
        tests::input,
        tests::seconds
    )
    == tests::expected_result_p1
);

TEST_CASE("day14 : distance", "[day14]") {
    CHECK(winning_distance(tests::input, tests::seconds) == tests::expected_result_p1);
}
// Exceeds clang constexpr limits: runtime only
TEST_CASE("day14 : points", "[day14]") {
    CHECK(winning_points(tests::input, tests::seconds) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day14 : puzzle input", "[day14][input]") {
    CHECK(part1(inputs::day14) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day14) == tests::puzzle_expected_p2);
}
