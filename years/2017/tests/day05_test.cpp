#include <aoc/assert.hpp>
#include <aoc2017/day05.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day05;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day05 : part1", "[day05]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day05 : part2", "[day05]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day05 : puzzle input part1", "[day05][input]") {
    CHECK(part1(inputs::day05) == tests::puzzle_expected_p1);
}
TEST_CASE("day05 : puzzle input part2", "[day05][input]") {
    CHECK(part2(inputs::day05) == tests::puzzle_expected_p2);
}
