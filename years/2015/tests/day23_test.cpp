#include <aoc/assert.hpp>
#include <aoc2015/day23.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day23;

AOC_STATIC_ASSERT(
    run(tests::input,
        0)
        .at(0)
    == tests::expected_a
);

TEST_CASE("day23 : run", "[day23]") {
    CHECK(run(tests::input, 0).at(0) == tests::expected_a);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day23 : puzzle input", "[day23][input]") {
    CHECK(part1(inputs::day23) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day23) == tests::puzzle_expected_p2);
}
