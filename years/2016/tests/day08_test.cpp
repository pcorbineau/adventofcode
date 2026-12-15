#include <aoc/assert.hpp>
#include <aoc2016/day08.hpp>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day08;

AOC_STATIC_ASSERT(
    std::ranges::equal(
        display(
            tests::input,
            tests::width,
            tests::height
        ),
        tests::expected_display
    )
);
AOC_STATIC_ASSERT(
    lit_pixels(display(
        tests::input,
        tests::width,
        tests::height
    ))
    == tests::expected_lit
);

TEST_CASE("day08 : example 1", "[day08]") {
    CHECK(
        std::ranges::equal(
            display(tests::input, tests::width, tests::height),
            tests::expected_display
        )
    );
}
TEST_CASE("day08 : example 2", "[day08]") {
    CHECK(lit_pixels(display(tests::input, tests::width, tests::height)) == tests::expected_lit);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day08 : puzzle part1", "[day08][input]") {
    CHECK(part1(inputs::day08) == tests::puzzle_expected_p1);
}
TEST_CASE("day08 : puzzle part2", "[day08][input]") {
    CHECK(part2(inputs::day08) == tests::puzzle_expected_p2);
}
