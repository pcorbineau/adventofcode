#include <aoc2024/day24.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2024;
using namespace aoc::y2024::day24;

static_assert(part1(tests::input_1) == tests::expected_result_p1_1);
static_assert(part1(tests::input_2) == tests::expected_result_p1_2);

TEST_CASE("day24 : part1 example 1", "[day24]") {
    CHECK(part1(tests::input_1) == tests::expected_result_p1_1);
}
TEST_CASE("day24 : part1 example 2", "[day24]") {
    CHECK(part1(tests::input_2) == tests::expected_result_p1_2);
}

// The part2 example is not an adder
// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day24 : puzzle input part1", "[day24][input]") {
    CHECK(part1(inputs::day24) == tests::puzzle_expected_p1);
}
TEST_CASE("day24 : puzzle input part2", "[day24][input]") {
    CHECK(part2(inputs::day24) == tests::puzzle_expected_p2);
}
