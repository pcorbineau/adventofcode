#include <aoc/assert.hpp>
#include <aoc2017/day10.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day10;

AOC_STATIC_ASSERT(
    part1(
        tests::input_p1,
        tests::size_p1
    )
    == tests::expected_result_p1
);
// Remaining examples exceed constexpr limits: runtime only

TEST_CASE("day10 : part1", "[day10]") {
    CHECK(part1(tests::input_p1, tests::size_p1) == tests::expected_result_p1);
}
TEST_CASE("day10 : part2", "[day10]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day10 : puzzle input", "[day10][input]") {
    CHECK(part1(inputs::day10) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day10) == tests::puzzle_expected_p2);
}
