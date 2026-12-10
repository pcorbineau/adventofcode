#include <aoc2026/day10.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2026;
using namespace aoc::y2026::day10;

static_assert(compute_region(tests::region_1) == tests::expected_region_p1_1);
static_assert(compute_region(tests::region_2) == tests::expected_region_p1_2);
static_assert(compute_region(tests::region_3) == tests::expected_region_p1_3);
static_assert(compute_region_together(tests::region_1) == tests::expected_region_p2_1);
static_assert(compute_region_together(tests::region_2) == tests::expected_region_p2_2);
// No static_assert for region 3 nor part2: exceeds the default constexpr limits
static_assert(part1(tests::input) == tests::expected_result_p1);

TEST_CASE("day10 : regions", "[day10]") {
    CHECK(compute_region(tests::region_1) == tests::expected_region_p1_1);
    CHECK(compute_region(tests::region_2) == tests::expected_region_p1_2);
    CHECK(compute_region(tests::region_3) == tests::expected_region_p1_3);
    CHECK(compute_region_together(tests::region_1) == tests::expected_region_p2_1);
    CHECK(compute_region_together(tests::region_2) == tests::expected_region_p2_2);
    CHECK(compute_region_together(tests::region_3) == tests::expected_region_p2_3);
}
TEST_CASE("day10 : part1", "[day10]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day10 : part2", "[day10]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// No static_assert: exceeds the default constexpr limits
TEST_CASE("day10 : puzzle input", "[day10][input]") {
    CHECK(part1(inputs::day10) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day10) == tests::puzzle_expected_p2);
}
