#include <aoc/assert.hpp>
#include <aoc2026/day02.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2026;
using namespace aoc::y2026::day02;

AOC_STATIC_ASSERT(part1(tests::input_1_1) == tests::expected_result_p1_1);
AOC_STATIC_ASSERT(part1(tests::input_1_2) == tests::expected_result_p1_2);
AOC_STATIC_ASSERT(part1(tests::input_1_3) == tests::expected_result_p1_3);
AOC_STATIC_ASSERT(part1(tests::input_1_4) == tests::expected_result_p1_4);
AOC_STATIC_ASSERT(part1("vobbov\n") == 23);
AOC_STATIC_ASSERT(part2(tests::input_2_1) == tests::expected_result_p2_1);
AOC_STATIC_ASSERT(part2(tests::input_2_2) == tests::expected_result_p2_2);
AOC_STATIC_ASSERT(part2(tests::input_2_3) == tests::expected_result_p2_3);
AOC_STATIC_ASSERT(part2(tests::input_2_4) == tests::expected_result_p2_4);

AOC_STATIC_ASSERT(part1(inputs::day02) == tests::puzzle_expected_p1);
// part2 puzzle input exceeds clang's constexpr limits: runtime only

TEST_CASE("day02 : part1", "[day02]") {
    CHECK(part1(tests::input_1_1) == tests::expected_result_p1_1);
    CHECK(part1(tests::input_1_2) == tests::expected_result_p1_2);
    CHECK(part1(tests::input_1_3) == tests::expected_result_p1_3);
    CHECK(part1(tests::input_1_4) == tests::expected_result_p1_4);

    CHECK(part1("vobbov\n") == 23);
}
TEST_CASE("day02 : part2", "[day02]") {
    CHECK(part2(tests::input_2_1) == tests::expected_result_p2_1);
    CHECK(part2(tests::input_2_2) == tests::expected_result_p2_2);
    CHECK(part2(tests::input_2_3) == tests::expected_result_p2_3);
    CHECK(part2(tests::input_2_4) == tests::expected_result_p2_4);
}

TEST_CASE("day02 : puzzle input", "[day02][input]") {
    CHECK(part1(inputs::day02) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day02) == tests::puzzle_expected_p2);
}
