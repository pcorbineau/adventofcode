#include <aoc/assert.hpp>
#include <aoc2016/day18.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day18;

AOC_STATIC_ASSERT(
    safe_tiles(
        tests::input,
        tests::rows
    )
    == tests::expected_safe
);

TEST_CASE("day18 : example 1", "[day18]") {
    CHECK(safe_tiles(tests::input, tests::rows) == tests::expected_safe);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day18 : puzzle part1", "[day18][input]") {
    CHECK(part1(inputs::day18) == tests::puzzle_expected_p1);
}
TEST_CASE("day18 : puzzle part2", "[day18][input]") {
    CHECK(part2(inputs::day18) == tests::puzzle_expected_p2);
}
