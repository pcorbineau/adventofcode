#include <aoc/assert.hpp>
#include <aoc2023/day10.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2023;
using namespace aoc::y2023::day10;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part1(tests::input_complex) == tests::expected_result_p1_complex);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input_p2) == tests::expected_result_p2);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input_p2_larger) == tests::expected_result_p2_larger);

TEST_CASE("day10 : part1", "[day10]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
    CHECK(part1(tests::input_complex) == tests::expected_result_p1_complex);
}
TEST_CASE("day10 : part2", "[day10]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
    CHECK(part2(tests::input_p2_larger) == tests::expected_result_p2_larger);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day10 : puzzle input", "[day10][input]") {
    CHECK(part1(inputs::day10) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day10) == tests::puzzle_expected_p2);
}
