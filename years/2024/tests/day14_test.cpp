#include <aoc/assert.hpp>
#include <aoc2024/day14.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2024;
using namespace aoc::y2024::day14;

AOC_STATIC_ASSERT(
    part1(
        tests::input,
        tests::width,
        tests::height
    )
    == tests::expected_result_p1
);

TEST_CASE("day14 : part1", "[day14]") {
    CHECK(part1(tests::input, tests::width, tests::height) == tests::expected_result_p1);
}

// The example has no tree for part2
// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day14 : puzzle input part1", "[day14][input]") {
    CHECK(part1(inputs::day14) == tests::puzzle_expected_p1);
}
TEST_CASE("day14 : puzzle input part2", "[day14][input]") {
    CHECK(part2(inputs::day14) == tests::puzzle_expected_p2);
}
