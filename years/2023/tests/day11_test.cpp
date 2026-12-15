#include <aoc/assert.hpp>
#include <aoc2023/day11.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2023;
using namespace aoc::y2023::day11;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(
    distances(
        tests::input,
        10
    )
    == tests::expected_10
);
AOC_STATIC_ASSERT(
    distances(
        tests::input,
        100
    )
    == tests::expected_100
);

TEST_CASE("day11 : part1", "[day11]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day11 : expansion", "[day11]") {
    CHECK(distances(tests::input, 10) == tests::expected_10);
    CHECK(distances(tests::input, 100) == tests::expected_100);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day11 : puzzle input", "[day11][input]") {
    CHECK(part1(inputs::day11) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day11) == tests::puzzle_expected_p2);
}
