#include <aoc/assert.hpp>
#include <aoc2015/day11.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day11;

AOC_STATIC_ASSERT_HEAVY(part1(tests::input) == tests::expected_result_p1);

TEST_CASE("day11 : part1", "[day11]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
// Long search exceeds constexpr limits: runtime only
TEST_CASE("day11 : next password", "[day11]") {
    CHECK(next_password(tests::input_2) == tests::expected_result_2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day11 : puzzle input", "[day11][input]") {
    CHECK(part1(inputs::day11) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day11) == tests::puzzle_expected_p2);
}
