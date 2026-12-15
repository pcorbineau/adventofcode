#include <aoc/assert.hpp>
#include <aoc2019/day22.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day22;

AOC_STATIC_ASSERT(
    part1(
        tests::input,
        tests::size_p1,
        tests::card
    )
    == tests::expected_result_p1
);
AOC_STATIC_ASSERT(
    part2(
        tests::input,
        tests::size_p2,
        tests::times,
        tests::position
    )
    == tests::expected_result_p2
);

TEST_CASE("day22 : example 1", "[day22]") {
    CHECK(part1(tests::input, tests::size_p1, tests::card) == tests::expected_result_p1);
}
TEST_CASE("day22 : example 2", "[day22]") {
    CHECK(
        part2(tests::input, tests::size_p2, tests::times, tests::position)
        == tests::expected_result_p2
    );
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day22 : puzzle input", "[day22][input]") {
    CHECK(part1(inputs::day22) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day22) == tests::puzzle_expected_p2);
}
