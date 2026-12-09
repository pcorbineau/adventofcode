#include <aoc2019/day16.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day16;

static_assert(part1(tests::input_p1) == tests::expected_result_p1);

TEST_CASE("day16 : example 1", "[day16]") {
    CHECK(part1(tests::input_p1) == tests::expected_result_p1);
}
// Exceeds constexpr limits: runtime only
TEST_CASE("day16 : example 2", "[day16]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day16 : puzzle input", "[day16][input]") {
    CHECK(part1(inputs::day16) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day16) == tests::puzzle_expected_p2);
}
