#include <aoc2023/day20.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2023;
using namespace aoc::y2023::day20;

static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part1(tests::input_interesting) == tests::expected_result_p1_interesting);

TEST_CASE("day20 : part1", "[day20]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
    CHECK(part1(tests::input_interesting) == tests::expected_result_p1_interesting);
}

// Part 2 has no example. Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day20 : puzzle input", "[day20][input]") {
    CHECK(part1(inputs::day20) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day20) == tests::puzzle_expected_p2);
}
