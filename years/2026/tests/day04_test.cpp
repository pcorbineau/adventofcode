#include <aoc/assert.hpp>
#include <aoc2026/day04.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2026;
using namespace aoc::y2026::day04;

AOC_STATIC_ASSERT(fewest_instructions(tests::input_p1_1) == tests::expected_result_p1_1);
AOC_STATIC_ASSERT(fewest_instructions(tests::input_p1_2) == tests::expected_result_p1_2);
AOC_STATIC_ASSERT(fewest_instructions(tests::input_p1_3) == tests::expected_result_p1_3);
AOC_STATIC_ASSERT(fewest_instructions(tests::input_p1_4) == tests::expected_result_p1_4);
AOC_STATIC_ASSERT(fewest_instructions(tests::input_p1_5) == tests::expected_result_p1_5);
AOC_STATIC_ASSERT(fewest_instructions(tests::input_p1_6) == tests::expected_result_p1_6);
AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input_p2) == tests::expected_result_p2);

TEST_CASE("day04 : fewest instructions per barcode", "[day04]") {
    CHECK(fewest_instructions(tests::input_p1_1) == tests::expected_result_p1_1);
    CHECK(fewest_instructions(tests::input_p1_2) == tests::expected_result_p1_2);
    CHECK(fewest_instructions(tests::input_p1_3) == tests::expected_result_p1_3);
    CHECK(fewest_instructions(tests::input_p1_4) == tests::expected_result_p1_4);
    CHECK(fewest_instructions(tests::input_p1_5) == tests::expected_result_p1_5);
    CHECK(fewest_instructions(tests::input_p1_6) == tests::expected_result_p1_6);
}
TEST_CASE("day04 : part1", "[day04]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day04 : part2", "[day04]") {
    CHECK(part2(tests::input_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day04 : puzzle input", "[day04][input]") {
    CHECK(part1(inputs::day04) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day04) == tests::puzzle_expected_p2);
}
