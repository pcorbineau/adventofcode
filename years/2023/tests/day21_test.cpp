#include <aoc/assert.hpp>
#include <aoc2023/day21.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2023;
using namespace aoc::y2023::day21;

AOC_STATIC_ASSERT(
    reachable(
        tests::input,
        6
    )
    == tests::expected_result_p1
);

TEST_CASE("day21 : part1", "[day21]") {
    CHECK(reachable(tests::input, 6) == tests::expected_result_p1);
}

// Part 2 relies on properties of the real input only. Puzzle input exceeds
// constexpr limits: runtime only
TEST_CASE("day21 : puzzle input", "[day21][input]") {
    CHECK(part1(inputs::day21) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day21) == tests::puzzle_expected_p2);
}
