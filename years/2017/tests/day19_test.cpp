#include <aoc/assert.hpp>
#include <aoc2017/day19.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day19;

AOC_STATIC_ASSERT_HEAVY(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT_HEAVY(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day19 : part1", "[day19]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day19 : part2", "[day19]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day19 : puzzle input", "[day19][input]") {
    CHECK(part1(inputs::day19) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day19) == tests::puzzle_expected_p2);
}
