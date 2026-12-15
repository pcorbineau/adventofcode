#include <aoc/assert.hpp>
#include <aoc2018/day20.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day20;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(
    part2(
        tests::input,
        tests::doors
    )
    == tests::expected_result_p2
);
AOC_STATIC_ASSERT(part1(tests::input_18) == tests::expected_18);
AOC_STATIC_ASSERT(part1(tests::input_23) == tests::expected_23);
AOC_STATIC_ASSERT(part1(tests::input_31) == tests::expected_31);

TEST_CASE("day20 : part1", "[day20]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
    CHECK(part1(tests::input_18) == tests::expected_18);
    CHECK(part1(tests::input_23) == tests::expected_23);
    CHECK(part1(tests::input_31) == tests::expected_31);
}
TEST_CASE("day20 : part2", "[day20]") {
    CHECK(part2(tests::input, tests::doors) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day20 : puzzle input", "[day20][input]") {
    CHECK(part1(inputs::day20) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day20) == tests::puzzle_expected_p2);
}
