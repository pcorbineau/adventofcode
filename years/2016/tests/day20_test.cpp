#include <aoc/assert.hpp>
#include <aoc2016/day20.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day20;

AOC_STATIC_ASSERT(
    allowed(
        tests::input,
        tests::max
    )
        .front()
        .first
    == tests::expected_lowest
);
AOC_STATIC_ASSERT(
    allowed_count(
        tests::input,
        tests::max
    )
    == tests::expected_count
);

TEST_CASE("day20 : example 1", "[day20]") {
    CHECK(allowed(tests::input, tests::max).front().first == tests::expected_lowest);
}
TEST_CASE("day20 : example 2", "[day20]") {
    CHECK(allowed_count(tests::input, tests::max) == tests::expected_count);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day20 : puzzle part1", "[day20][input]") {
    CHECK(part1(inputs::day20) == tests::puzzle_expected_p1);
}
TEST_CASE("day20 : puzzle part2", "[day20][input]") {
    CHECK(part2(inputs::day20) == tests::puzzle_expected_p2);
}
