#include <aoc/assert.hpp>
#include <aoc2024/day16.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2024;
using namespace aoc::y2024::day16;

AOC_STATIC_ASSERT(part1(tests::input_1) == tests::expected_result_p1_1);
AOC_STATIC_ASSERT(part1(tests::input_2) == tests::expected_result_p1_2);
AOC_STATIC_ASSERT(part2(tests::input_1) == tests::expected_result_p2_1);
// part2 example 2 exceeds constexpr limits (clang): runtime only

TEST_CASE("day16 : part1 example 1", "[day16]") {
    CHECK(part1(tests::input_1) == tests::expected_result_p1_1);
}
TEST_CASE("day16 : part1 example 2", "[day16]") {
    CHECK(part1(tests::input_2) == tests::expected_result_p1_2);
}
TEST_CASE("day16 : part2 example 1", "[day16]") {
    CHECK(part2(tests::input_1) == tests::expected_result_p2_1);
}
TEST_CASE("day16 : part2 example 2", "[day16]") {
    CHECK(part2(tests::input_2) == tests::expected_result_p2_2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day16 : puzzle input part1", "[day16][input]") {
    CHECK(part1(inputs::day16) == tests::puzzle_expected_p1);
}
TEST_CASE("day16 : puzzle input part2", "[day16][input]") {
    CHECK(part2(inputs::day16) == tests::puzzle_expected_p2);
}
