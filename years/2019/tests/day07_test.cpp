#include <aoc2019/day07.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day07;

static_assert(part1(tests::input_p1) == tests::expected_result_p1);

TEST_CASE("day07 : example 1", "[day07]") {
    CHECK(part1(tests::input_p1) == tests::expected_result_p1);
}
// Exceeds constexpr limits: runtime only
TEST_CASE("day07 : example 2", "[day07]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day07 : puzzle input", "[day07][input]") {
    CHECK(part1(inputs::day07) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day07) == tests::puzzle_expected_p2);
}
