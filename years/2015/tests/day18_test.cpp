#include <aoc/assert.hpp>
#include <aoc2015/day18.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day18;

AOC_STATIC_ASSERT(
    animate(
        tests::input,
        4,
        false
    )
    == tests::expected_result_p1
);
AOC_STATIC_ASSERT(
    animate(
        tests::input,
        5,
        true
    )
    == tests::expected_result_p2
);

TEST_CASE("day18 : animate", "[day18]") {
    CHECK(animate(tests::input, 4, false) == tests::expected_result_p1);
}
TEST_CASE("day18 : stuck corners", "[day18]") {
    CHECK(animate(tests::input, 5, true) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day18 : puzzle input", "[day18][input]") {
    CHECK(part1(inputs::day18) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day18) == tests::puzzle_expected_p2);
}
