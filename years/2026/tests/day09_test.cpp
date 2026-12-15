#include <aoc/assert.hpp>
#include <aoc2026/day09.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2026;
using namespace aoc::y2026::day09;

AOC_STATIC_ASSERT(parse_input(tests::input_1).width == 6);
AOC_STATIC_ASSERT(parse_input(tests::input_1).height == 6);
AOC_STATIC_ASSERT(to_string(parse_input(tests::input_1)) == tests::input_1);
AOC_STATIC_ASSERT(to_string(parse_input(tests::input_3)) == tests::input_3);
AOC_STATIC_ASSERT(to_string(deduced(parse_input(tests::input_1))) == tests::deduced_1);
AOC_STATIC_ASSERT(to_string(deduced(parse_input(tests::input_2))) == tests::deduced_2);
AOC_STATIC_ASSERT(to_string(deduced(parse_input(tests::input_3))) == tests::deduced_3);
AOC_STATIC_ASSERT_HEAVY(
    repaired(deduced(parse_input(tests::input_1))).transform(day09::to_string) == tests::repaired_1
);
AOC_STATIC_ASSERT_HEAVY(
    repaired(deduced(parse_input(tests::input_2))).transform(day09::to_string) == tests::repaired_2
);
AOC_STATIC_ASSERT_HEAVY(
    repaired(deduced(parse_input(tests::input_3))).transform(day09::to_string) == tests::repaired_3
);
AOC_STATIC_ASSERT(part1(tests::input_1) == tests::expected_result_p1_1);
AOC_STATIC_ASSERT(part1(tests::input_2) == tests::expected_result_p1_2);
AOC_STATIC_ASSERT(part1(tests::input_3) == tests::expected_result_p1_3);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input_1) == tests::expected_result_p2_1);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input_2) == tests::expected_result_p2_2);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input_3) == tests::expected_result_p2_3);

TEST_CASE("day09 : parse_input", "[day09]") {
    const auto board = parse_input(tests::input_1);
    CHECK(board.width == 6);
    CHECK(board.height == 6);
    CHECK(to_string(board) == tests::input_1);
}
TEST_CASE("day09 : deduced", "[day09]") {
    CHECK(to_string(deduced(parse_input(tests::input_1))) == tests::deduced_1);
    CHECK(to_string(deduced(parse_input(tests::input_2))) == tests::deduced_2);
    CHECK(to_string(deduced(parse_input(tests::input_3))) == tests::deduced_3);
}
TEST_CASE("day09 : repaired", "[day09]") {
    CHECK(
        repaired(deduced(parse_input(tests::input_1))).transform(day09::to_string)
        == tests::repaired_1
    );
    CHECK(
        repaired(deduced(parse_input(tests::input_2))).transform(day09::to_string)
        == tests::repaired_2
    );
    CHECK(
        repaired(deduced(parse_input(tests::input_3))).transform(day09::to_string)
        == tests::repaired_3
    );
}
TEST_CASE("day09 : part1", "[day09]") {
    CHECK(part1(tests::input_1) == tests::expected_result_p1_1);
    CHECK(part1(tests::input_2) == tests::expected_result_p1_2);
    CHECK(part1(tests::input_3) == tests::expected_result_p1_3);
}
TEST_CASE("day09 : part2", "[day09]") {
    CHECK(part2(tests::input_1) == tests::expected_result_p2_1);
    CHECK(part2(tests::input_2) == tests::expected_result_p2_2);
    CHECK(part2(tests::input_3) == tests::expected_result_p2_3);
}
// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day09 : puzzle input", "[day09][input]") {
    CHECK(part1(inputs::day09) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day09) == tests::puzzle_expected_p2);
}
