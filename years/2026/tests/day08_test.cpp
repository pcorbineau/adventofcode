#include <aoc/assert.hpp>
#include <aoc2026/day08.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2026;
using namespace aoc::y2026::day08;

AOC_STATIC_ASSERT(parse_input(tests::input).seed == "abcde");
AOC_STATIC_ASSERT(parse_input(tests::input).start == 60);
AOC_STATIC_ASSERT(parse_input(tests::input).length == 8);
AOC_STATIC_ASSERT(part1(inputs::day08) == tests::puzzle_expected_p1);
AOC_STATIC_ASSERT(part2(inputs::day08) == tests::puzzle_expected_p2);
AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day08 : parse_input", "[day08]") {
    const auto password = parse_input(tests::input);
    CHECK(password.seed == "abcde");
    CHECK(password.start == 60);
    CHECK(password.length == 8);
}

TEST_CASE("day08 : part1", "[day08]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day08 : part2", "[day08]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

TEST_CASE("day08 : puzzle input", "[day08][input]") {
    CHECK(part1(inputs::day08) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day08) == tests::puzzle_expected_p2);
}
