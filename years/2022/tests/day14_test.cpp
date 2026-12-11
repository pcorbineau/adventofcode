#include <aoc/assert.hpp>
#include <aoc2022/day14.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2022;
using namespace aoc::y2022::day14;

AOC_STATIC_ASSERT_HEAVY(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day14 : part1", "[day14]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day14 : part2", "[day14]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day14 : puzzle input", "[day14][input]") {
    CHECK(part1(inputs::day14) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day14) == tests::puzzle_expected_p2);
}
