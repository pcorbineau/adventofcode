#include <aoc2016/day05.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day05;

// Too many MD5 hashes for constexpr evaluation
TEST_CASE("day05 : example 1", "[day05]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
// Too many MD5 hashes for constexpr evaluation
TEST_CASE("day05 : example 2", "[day05]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day05 : puzzle part1", "[day05][input]") {
    CHECK(part1(inputs::day05) == tests::puzzle_expected_p1);
}
TEST_CASE("day05 : puzzle part2", "[day05][input]") {
    CHECK(part2(inputs::day05) == tests::puzzle_expected_p2);
}
