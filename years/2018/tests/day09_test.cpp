#include <aoc/assert.hpp>
#include <aoc2018/day09.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day09;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);
AOC_STATIC_ASSERT(part1(tests::input_larger) == tests::expected_larger);

TEST_CASE("day09 : part1", "[day09]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
    CHECK(part1(tests::input_larger) == tests::expected_larger);
}
TEST_CASE("day09 : part2", "[day09]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day09 : puzzle input", "[day09][input]") {
    CHECK(part1(inputs::day09) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day09) == tests::puzzle_expected_p2);
}
