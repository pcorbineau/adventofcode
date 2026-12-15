#include <aoc/assert.hpp>
#include <aoc2019/day02.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day02;

AOC_STATIC_ASSERT(
    part1(
        tests::input,
        tests::noun,
        tests::verb
    )
    == tests::expected_result_p1
);
AOC_STATIC_ASSERT(
    part2(
        tests::input,
        tests::target
    )
    == tests::expected_result_p2
);

TEST_CASE("day02 : example 1", "[day02]") {
    CHECK(part1(tests::input, tests::noun, tests::verb) == tests::expected_result_p1);
}
TEST_CASE("day02 : example 2", "[day02]") {
    CHECK(part2(tests::input, tests::target) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day02 : puzzle input", "[day02][input]") {
    CHECK(part1(inputs::day02) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day02) == tests::puzzle_expected_p2);
}
