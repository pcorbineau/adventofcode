#include <aoc/assert.hpp>
#include <aoc2018/day14.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day14;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input_p2) == tests::expected_result_p2);
AOC_STATIC_ASSERT(part2(tests::input_leading_zero) == tests::expected_leading_zero);

TEST_CASE("day14 : part1", "[day14]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day14 : part2", "[day14]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
    CHECK(part2(tests::input_leading_zero) == tests::expected_leading_zero);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day14 : puzzle input", "[day14][input]") {
    CHECK(part1(inputs::day14) == tests::puzzle_expected_p1);
}
TEST_CASE("day14 : puzzle input part2", "[day14][input]") {
    CHECK(part2(inputs::day14) == tests::puzzle_expected_p2);
}
