#include <aoc/assert.hpp>
#include <aoc2018/day01.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day01;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input) == tests::expected_result_p2);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input_zero) == tests::expected_zero);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input_negative) == tests::expected_negative);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input_seven) == tests::expected_seven);

TEST_CASE("day01 : part1", "[day01]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day01 : part2", "[day01]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
    CHECK(part2(tests::input_zero) == tests::expected_zero);
    CHECK(part2(tests::input_negative) == tests::expected_negative);
    CHECK(part2(tests::input_seven) == tests::expected_seven);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day01 : puzzle input", "[day01][input]") {
    CHECK(part1(inputs::day01) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day01) == tests::puzzle_expected_p2);
}
