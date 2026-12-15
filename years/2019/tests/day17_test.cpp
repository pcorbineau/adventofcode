#include <aoc/assert.hpp>
#include <aoc2019/day17.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day17;

AOC_STATIC_ASSERT(alignment(tests::view) == tests::expected_alignment);
AOC_STATIC_ASSERT(join(path(tests::path_view)) == tests::expected_path);
AOC_STATIC_ASSERT_HEAVY(routine(path(tests::path_view)) == tests::expected_routine);

TEST_CASE("day17 : example 1", "[day17]") {
    CHECK(alignment(tests::view) == tests::expected_alignment);
}
TEST_CASE("day17 : example 2", "[day17]") {
    CHECK(join(path(tests::path_view)) == tests::expected_path);
}
TEST_CASE("day17 : example 3", "[day17]") {
    CHECK(routine(path(tests::path_view)) == tests::expected_routine);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day17 : puzzle input", "[day17][input]") {
    CHECK(part1(inputs::day17) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day17) == tests::puzzle_expected_p2);
}
