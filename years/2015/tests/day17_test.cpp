#include <aoc/assert.hpp>
#include <aoc2015/day17.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day17;

AOC_STATIC_ASSERT(
    combinations(
        tests::input,
        tests::volume
    )
    == tests::expected_result_p1
);
AOC_STATIC_ASSERT(
    fewest_combinations(
        tests::input,
        tests::volume
    )
    == tests::expected_result_p2
);

TEST_CASE("day17 : combinations", "[day17]") {
    CHECK(combinations(tests::input, tests::volume) == tests::expected_result_p1);
}
TEST_CASE("day17 : fewest", "[day17]") {
    CHECK(fewest_combinations(tests::input, tests::volume) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day17 : puzzle input", "[day17][input]") {
    CHECK(part1(inputs::day17) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day17) == tests::puzzle_expected_p2);
}
