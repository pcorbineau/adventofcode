#include <aoc/assert.hpp>
#include <aoc2024/day06.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2024;
using namespace aoc::y2024::day06;

AOC_STATIC_ASSERT_HEAVY(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day06 : part1", "[day06]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day06 : part2", "[day06]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day06 : puzzle input part1", "[day06][input]") {
    CHECK(part1(inputs::day06) == tests::puzzle_expected_p1);
}
TEST_CASE("day06 : puzzle input part2", "[day06][input]") {
    CHECK(part2(inputs::day06) == tests::puzzle_expected_p2);
}
