#include <aoc/assert.hpp>
#include <aoc2018/day21.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day21;

// No example; part 2 exceeds constexpr limits
AOC_STATIC_ASSERT(part1(inputs::day21) == tests::puzzle_expected_p1);

TEST_CASE("day21 : puzzle input", "[day21][input]") {
    CHECK(part1(inputs::day21) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day21) == tests::puzzle_expected_p2);
}
