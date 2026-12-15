#include <aoc/assert.hpp>
#include <aoc2025/day01.hpp>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>

using namespace aoc;
using namespace aoc::y2025;
using namespace aoc::y2025::day01;

AOC_STATIC_ASSERT(
    std::ranges::equal(
        parse_input(tests::input),
        tests::expected_parsed
    )
);
AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day01 : parse input", "[day01]") {
    CHECK(std::ranges::equal(parse_input(tests::input), tests::expected_parsed));
}
TEST_CASE("day01 : part1", "[day01]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day01 : part2", "[day01]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day01 : puzzle input", "[day01][input]") {
    CHECK(part1(inputs::day01) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day01) == tests::puzzle_expected_p2);
}
