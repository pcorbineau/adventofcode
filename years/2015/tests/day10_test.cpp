#include <aoc/assert.hpp>
#include <aoc2015/day10.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day10;

AOC_STATIC_ASSERT(
    length_after(
        tests::input,
        5
    )
    == tests::expected_after_5
);

TEST_CASE("day10 : length after 5 rounds", "[day10]") {
    CHECK(length_after(tests::input, 5) == tests::expected_after_5);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day10 : puzzle input", "[day10][input]") {
    CHECK(part1(inputs::day10) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day10) == tests::puzzle_expected_p2);
}
