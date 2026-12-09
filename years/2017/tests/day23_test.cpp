#include <aoc2017/day23.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day23;


// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day23 : puzzle input", "[day23][input]") {
    CHECK(part1(inputs::day23) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day23) == tests::puzzle_expected_p2);
}
