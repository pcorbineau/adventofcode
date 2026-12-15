#include <aoc/assert.hpp>
#include <aoc2016/day16.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day16;

AOC_STATIC_ASSERT(
    checksum(
        tests::input,
        tests::disk_size
    )
    == tests::expected_checksum
);

TEST_CASE("day16 : example 1", "[day16]") {
    CHECK(checksum(tests::input, tests::disk_size) == tests::expected_checksum);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day16 : puzzle part1", "[day16][input]") {
    CHECK(part1(inputs::day16) == tests::puzzle_expected_p1);
}
TEST_CASE("day16 : puzzle part2", "[day16][input]") {
    CHECK(part2(inputs::day16) == tests::puzzle_expected_p2);
}
