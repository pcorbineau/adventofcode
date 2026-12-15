#include <aoc/assert.hpp>
#include <aoc2024/day04.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2024;
using namespace aoc::y2024::day04;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day04 : part1", "[day04]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day04 : part2", "[day04]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day04 : puzzle input part1", "[day04][input]") {
    CHECK(part1(inputs::day04) == tests::puzzle_expected_p1);
}
TEST_CASE("day04 : puzzle input part2", "[day04][input]") {
    CHECK(part2(inputs::day04) == tests::puzzle_expected_p2);
}
