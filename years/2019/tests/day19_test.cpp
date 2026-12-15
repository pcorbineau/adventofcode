#include <aoc/assert.hpp>
#include <aoc2019/day19.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day19;

AOC_STATIC_ASSERT(
    affected(
        scan(parse_grid(tests::map)),
        tests::size_p1
    )
    == tests::expected_result_p1
);
AOC_STATIC_ASSERT(
    closest_square(
        scan(parse_grid(tests::map)),
        tests::size_p2
    )
    == tests::expected_result_p2
);

TEST_CASE("day19 : example 1", "[day19]") {
    CHECK(affected(scan(parse_grid(tests::map)), tests::size_p1) == tests::expected_result_p1);
}
TEST_CASE("day19 : example 2", "[day19]") {
    CHECK(
        closest_square(scan(parse_grid(tests::map)), tests::size_p2) == tests::expected_result_p2
    );
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day19 : puzzle input", "[day19][input]") {
    CHECK(part1(inputs::day19) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day19) == tests::puzzle_expected_p2);
}
