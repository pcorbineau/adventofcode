#include <aoc/assert.hpp>
#include <aoc2026/day11.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2026;
using namespace aoc::y2026::day11;

AOC_STATIC_ASSERT(parse_line(tests::line_1) == tests::expected_line_1);
AOC_STATIC_ASSERT(parse_line(tests::line_2) == tests::expected_line_2);
AOC_STATIC_ASSERT(parse_line(tests::line_3) == tests::expected_line_3);
AOC_STATIC_ASSERT(parse_line(tests::line_4) == tests::expected_line_4);
AOC_STATIC_ASSERT(parse_line(tests::line_5) == tests::expected_line_5);

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day11 : parse_line", "[day11]") {
    CHECK(parse_line(tests::line_1) == tests::expected_line_1);
    CHECK(parse_line(tests::line_2) == tests::expected_line_2);
    CHECK(parse_line(tests::line_3) == tests::expected_line_3);
    CHECK(parse_line(tests::line_4) == tests::expected_line_4);
    CHECK(parse_line(tests::line_5) == tests::expected_line_5);
}

TEST_CASE("day11 : part1", "[day11]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day11 : part2", "[day11]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// No AOC_STATIC_ASSERT: exceeds the default constexpr limits
TEST_CASE("day11 : puzzle input", "[day11][input]") {
    CHECK(part1(inputs::day11) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day11) == tests::puzzle_expected_p2);
}
