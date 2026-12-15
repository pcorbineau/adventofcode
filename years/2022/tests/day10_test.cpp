#include <aoc/assert.hpp>
#include <aoc2022/day10.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2022;
using namespace aoc::y2022::day10;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(render(tests::input) == tests::expected_screen);

TEST_CASE("day10 : part1", "[day10]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day10 : screen", "[day10]") {
    CHECK(render(tests::input) == tests::expected_screen);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day10 : puzzle input", "[day10][input]") {
    CHECK(part1(inputs::day10) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day10) == tests::puzzle_expected_p2);
}
