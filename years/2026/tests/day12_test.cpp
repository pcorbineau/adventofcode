#include <aoc/assert.hpp>
#include <aoc2026/day12.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2026;
using namespace aoc::y2026::day12;

AOC_STATIC_ASSERT_HEAVY(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(part2(tests::input) == tests::expected_result_p2);
AOC_STATIC_ASSERT_HEAVY(
    solve(
        tests::input,
        0
    )
    == tests::expected_result_no_expansion
);

TEST_CASE("day12 : part1", "[day12]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
    CHECK(solve(tests::input, 0) == tests::expected_result_no_expansion);
}
TEST_CASE("day12 : part2", "[day12]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// No AOC_STATIC_ASSERT: exceeds the default constexpr limits
TEST_CASE("day12 : puzzle input", "[day12][input]") {
    CHECK(part1(inputs::day12) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day12) == tests::puzzle_expected_p2);
}
