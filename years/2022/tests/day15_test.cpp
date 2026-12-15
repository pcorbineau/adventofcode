#include <aoc/assert.hpp>
#include <aoc2022/day15.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2022;
using namespace aoc::y2022::day15;

AOC_STATIC_ASSERT(
    part1(
        tests::input,
        tests::row
    )
    == tests::expected_result_p1
);
AOC_STATIC_ASSERT(
    part2(
        tests::input,
        tests::limit
    )
    == tests::expected_result_p2
);

TEST_CASE("day15 : part1", "[day15]") {
    CHECK(part1(tests::input, tests::row) == tests::expected_result_p1);
}
TEST_CASE("day15 : part2", "[day15]") {
    CHECK(part2(tests::input, tests::limit) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day15 : puzzle input", "[day15][input]") {
    CHECK(part1(inputs::day15) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day15) == tests::puzzle_expected_p2);
}
