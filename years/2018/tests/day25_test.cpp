#include <aoc2018/day25.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day25;

static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part1(tests::input_4) == 4);
static_assert(part1(tests::input_3) == 3);
static_assert(part1(tests::input_8) == 8);

TEST_CASE("day25 : part1", "[day25]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
    CHECK(part1(tests::input_4) == 4);
    CHECK(part1(tests::input_3) == 3);
    CHECK(part1(tests::input_8) == 8);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day25 : puzzle input", "[day25][input]") {
    CHECK(part1(inputs::day25) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day25) == tests::puzzle_expected_p2);
}
