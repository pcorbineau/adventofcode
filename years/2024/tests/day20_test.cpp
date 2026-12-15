#include <aoc/assert.hpp>
#include <aoc2024/day20.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2024;
using namespace aoc::y2024::day20;

AOC_STATIC_ASSERT(
    part1(
        tests::input,
        tests::saving_p1
    )
    == tests::expected_result_p1
);
// part2 exceeds constexpr limits: runtime only

TEST_CASE("day20 : part1", "[day20]") {
    CHECK(part1(tests::input, tests::saving_p1) == tests::expected_result_p1);
}
TEST_CASE("day20 : part2", "[day20]") {
    CHECK(part2(tests::input, tests::saving_p2) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day20 : puzzle input part1", "[day20][input]") {
    CHECK(part1(inputs::day20) == tests::puzzle_expected_p1);
}
TEST_CASE("day20 : puzzle input part2", "[day20][input]") {
    CHECK(part2(inputs::day20) == tests::puzzle_expected_p2);
}
