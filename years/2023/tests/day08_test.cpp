#include <aoc/assert.hpp>
#include <aoc2023/day08.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2023;
using namespace aoc::y2023::day08;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part1(tests::input_repeat) == tests::expected_result_p1_repeat);
AOC_STATIC_ASSERT(part2(tests::input_p2) == tests::expected_result_p2);

TEST_CASE("day08 : part1", "[day08]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
    CHECK(part1(tests::input_repeat) == tests::expected_result_p1_repeat);
}
TEST_CASE("day08 : part2", "[day08]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day08 : puzzle input", "[day08][input]") {
    CHECK(part1(inputs::day08) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day08) == tests::puzzle_expected_p2);
}
