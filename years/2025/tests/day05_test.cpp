#include <aoc2025/day05.hpp>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>

using namespace aoc;
using namespace aoc::y2025;
using namespace aoc::y2025::day05;

static_assert(std::ranges::equal(
    merged(parse_input(tests::input).fresh),
    tests::expected_merged
));
static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day05 : merged", "[day05]") {
    CHECK(std::ranges::equal(merged(parse_input(tests::input).fresh), tests::expected_merged));
}
TEST_CASE("day05 : part1", "[day05]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day05 : part2", "[day05]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day05 : puzzle input", "[day05][input]") {
    CHECK(part1(inputs::day05) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day05) == tests::puzzle_expected_p2);
}
