#include <aoc2020/day19.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2020;
using namespace aoc::y2020::day19;

static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part2(tests::input_p2) == tests::expected_result_p2);
static_assert(part1(tests::input_p2) == tests::expected_result_p1_large);

TEST_CASE("day19 : part1", "[day19]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day19 : part2", "[day19]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}
TEST_CASE("day19 : example 2", "[day19]") {
    CHECK(part1(tests::input_p2) == tests::expected_result_p1_large);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day19 : puzzle input", "[day19][input]") {
    CHECK(part1(inputs::day19) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day19) == tests::puzzle_expected_p2);
}
