#include <aoc/assert.hpp>
#include <aoc2020/day23.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2020;
using namespace aoc::y2020::day23;

AOC_STATIC_ASSERT(
    part1(
        tests::input,
        tests::moves
    )
    == tests::expected_result_p1
);
// 10M moves exceed constexpr limits: runtime only
AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1_100);

TEST_CASE("day23 : part1", "[day23]") {
    CHECK(part1(tests::input, tests::moves) == tests::expected_result_p1);
}
TEST_CASE("day23 : part2", "[day23]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}
TEST_CASE("day23 : example 2", "[day23]") {
    CHECK(part1(tests::input) == tests::expected_result_p1_100);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day23 : puzzle input part1", "[day23][input]") {
    CHECK(part1(inputs::day23) == tests::puzzle_expected_p1);
}
TEST_CASE("day23 : puzzle input part2", "[day23][input]") {
    CHECK(part2(inputs::day23) == tests::puzzle_expected_p2);
}
