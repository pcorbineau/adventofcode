#include <aoc/assert.hpp>
#include <aoc2018/day24.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day24;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
// Part 2 exceeds constexpr limits: runtime only

TEST_CASE("day24 : part1", "[day24]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day24 : part2", "[day24]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day24 : puzzle input", "[day24][input]") {
    CHECK(part1(inputs::day24) == tests::puzzle_expected_p1);
}
TEST_CASE("day24 : puzzle input part2", "[day24][input]") {
    CHECK(part2(inputs::day24) == tests::puzzle_expected_p2);
}
