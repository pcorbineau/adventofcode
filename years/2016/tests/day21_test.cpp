#include <aoc/assert.hpp>
#include <aoc2016/day21.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day21;

AOC_STATIC_ASSERT_HEAVY(
    scramble(
        tests::input,
        tests::password
    )
    == tests::scrambled
);

TEST_CASE("day21 : example 1", "[day21]") {
    CHECK(scramble(tests::input, tests::password) == tests::scrambled);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day21 : puzzle part1", "[day21][input]") {
    CHECK(part1(inputs::day21) == tests::puzzle_expected_p1);
}
TEST_CASE("day21 : puzzle part2", "[day21][input]") {
    CHECK(part2(inputs::day21) == tests::puzzle_expected_p2);
}
