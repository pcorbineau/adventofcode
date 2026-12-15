#include <aoc/assert.hpp>
#include <aoc2017/day04.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day04;

AOC_STATIC_ASSERT(part1(tests::input_p1) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input_p2) == tests::expected_result_p2);

TEST_CASE("day04 : part1", "[day04]") {
    CHECK(part1(tests::input_p1) == tests::expected_result_p1);
}
TEST_CASE("day04 : part2", "[day04]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day04 : puzzle input", "[day04][input]") {
    CHECK(part1(inputs::day04) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day04) == tests::puzzle_expected_p2);
}
