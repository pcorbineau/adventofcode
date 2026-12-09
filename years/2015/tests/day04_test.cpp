#include <aoc2015/day04.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day04;

// Mining exceeds constexpr limits: runtime only
TEST_CASE("day04 : part1", "[day04]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day04 : puzzle input", "[day04][input]") {
    CHECK(part1(inputs::day04) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day04) == tests::puzzle_expected_p2);
}
