#include <aoc/assert.hpp>
#include <aoc2017/day16.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day16;

AOC_STATIC_ASSERT_HEAVY(
    part1(
        tests::input,
        tests::count
    )
    == tests::expected_result_p1
);
AOC_STATIC_ASSERT_HEAVY(
    part2(
        tests::input,
        tests::show
    )
    == tests::expected_result_p2
);

TEST_CASE("day16 : part1", "[day16]") {
    CHECK(part1(tests::input, tests::count) == tests::expected_result_p1);
}
TEST_CASE("day16 : part2", "[day16]") {
    CHECK(part2(tests::input, tests::show) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day16 : puzzle input", "[day16][input]") {
    CHECK(part1(inputs::day16) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day16) == tests::puzzle_expected_p2);
}
