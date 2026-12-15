#include <aoc/assert.hpp>
#include <aoc2024/day17.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2024;
using namespace aoc::y2024::day17;

AOC_STATIC_ASSERT(part1(tests::input_p1) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input_p2) == tests::expected_result_p2);

TEST_CASE("day17 : part1", "[day17]") {
    CHECK(part1(tests::input_p1) == tests::expected_result_p1);
}
TEST_CASE("day17 : part2", "[day17]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day17 : puzzle input part1", "[day17][input]") {
    CHECK(part1(inputs::day17) == tests::puzzle_expected_p1);
}
TEST_CASE("day17 : puzzle input part2", "[day17][input]") {
    CHECK(part2(inputs::day17) == tests::puzzle_expected_p2);
}
