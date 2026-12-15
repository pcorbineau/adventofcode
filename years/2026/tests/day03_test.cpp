#include <aoc/assert.hpp>
#include <aoc2026/day03.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2026;
using namespace aoc::y2026::day03;

AOC_STATIC_ASSERT(part1(tests::input_p1_1) == tests::expected_one_square);
AOC_STATIC_ASSERT(part1(tests::input_p1_2) == tests::expected_one_square);
AOC_STATIC_ASSERT(part1(tests::input_p1_3) == tests::expected_one_square);
AOC_STATIC_ASSERT(part1(tests::input_p1_4) == tests::expected_one_square);
AOC_STATIC_ASSERT(part1(tests::input_p1_5) == tests::expected_two_squares);
AOC_STATIC_ASSERT(part1(tests::input_p1_6) == tests::expected_two_squares);
AOC_STATIC_ASSERT(part1(tests::input_p1_7) == tests::expected_two_squares);
AOC_STATIC_ASSERT(part1(tests::input_p1_8) == tests::expected_two_squares);
AOC_STATIC_ASSERT(part1(tests::input_p1_9) == tests::expected_five_squares);
AOC_STATIC_ASSERT(part1(tests::input_p1_10) == tests::expected_thirty_squares);
AOC_STATIC_ASSERT(part2(tests::input_p2_1) == tests::expected_one_square);
AOC_STATIC_ASSERT(part2(tests::input_p2_2) == tests::expected_one_square);
AOC_STATIC_ASSERT(part2(tests::input_p2_3) == tests::expected_one_square);
AOC_STATIC_ASSERT(part2(tests::input_p2_4) == tests::expected_one_square);
AOC_STATIC_ASSERT(part2(tests::input_p2_5) == tests::expected_six_squares);
AOC_STATIC_ASSERT(part2(tests::input_p2_6) == tests::expected_six_squares);
AOC_STATIC_ASSERT(part2(tests::input_p2_7) == tests::expected_five_squares);
AOC_STATIC_ASSERT(part2(tests::input_p2_8) == tests::expected_196_squares);

TEST_CASE("day03 : part1 input expect one square", "[day03]") {
    CHECK(part1(tests::input_p1_1) == tests::expected_one_square);
    CHECK(part1(tests::input_p1_2) == tests::expected_one_square);
    CHECK(part1(tests::input_p1_3) == tests::expected_one_square);
    CHECK(part1(tests::input_p1_4) == tests::expected_one_square);
}
TEST_CASE("day03 : part1 input expect two squares", "[day03]") {
    CHECK(part1(tests::input_p1_5) == tests::expected_two_squares);
    CHECK(part1(tests::input_p1_6) == tests::expected_two_squares);
    CHECK(part1(tests::input_p1_7) == tests::expected_two_squares);
    CHECK(part1(tests::input_p1_8) == tests::expected_two_squares);
}
TEST_CASE("day03 : part1 input expect five squares", "[day03]") {
    CHECK(part1(tests::input_p1_9) == tests::expected_five_squares);
}
TEST_CASE("day03 : part1 input expect thirty squares", "[day03]") {
    CHECK(part1(tests::input_p1_10) == tests::expected_thirty_squares);
}

TEST_CASE("day03 : part2 input expect one square ", "[day03]") {
    CHECK(part2(tests::input_p2_1) == tests::expected_one_square);
    CHECK(part2(tests::input_p2_2) == tests::expected_one_square);
    CHECK(part2(tests::input_p2_3) == tests::expected_one_square);
    CHECK(part2(tests::input_p2_4) == tests::expected_one_square);
}
TEST_CASE("day03 : part2 input expect six squares ", "[day03]") {
    CHECK(part2(tests::input_p2_5) == tests::expected_six_squares);
    CHECK(part2(tests::input_p2_6) == tests::expected_six_squares);
}
TEST_CASE("day03 : part2 input expect five squares ", "[day03]") {
    CHECK(part2(tests::input_p2_7) == tests::expected_five_squares);
}
TEST_CASE("day03 : part2 input expect 196 squares ", "[day03]") {
    CHECK(part2(tests::input_p2_8) == tests::expected_196_squares);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day03 : puzzle input", "[day03][input]") {
    CHECK(part1(inputs::day03) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day03) == tests::puzzle_expected_p2);
}
