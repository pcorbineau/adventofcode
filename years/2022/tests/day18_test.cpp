#include <aoc/assert.hpp>
#include <aoc2022/day18.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2022;
using namespace aoc::y2022::day18;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
// part2 on the example exceeds clang constexpr limits: runtime only

TEST_CASE("day18 : part1", "[day18]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day18 : part2", "[day18]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day18 : puzzle input", "[day18][input]") {
    CHECK(part1(inputs::day18) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day18) == tests::puzzle_expected_p2);
}
