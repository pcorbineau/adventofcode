#include <aoc/assert.hpp>
#include <aoc2019/day18.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day18;

AOC_STATIC_ASSERT(part1(tests::input_p1) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input_p2) == tests::expected_result_p2);

TEST_CASE("day18 : example 1", "[day18]") {
    CHECK(part1(tests::input_p1) == tests::expected_result_p1);
}
TEST_CASE("day18 : example 2", "[day18]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day18 : puzzle input", "[day18][input]") {
    CHECK(part1(inputs::day18) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day18) == tests::puzzle_expected_p2);
}
