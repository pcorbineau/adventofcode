#include <aoc2016/day17.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day17;

// Too many MD5 hashes for constexpr evaluation
TEST_CASE("day17 : example 1", "[day17]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
// Too many MD5 hashes for constexpr evaluation
TEST_CASE("day17 : example 2", "[day17]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day17 : puzzle part1", "[day17][input]") {
    CHECK(part1(inputs::day17) == tests::puzzle_expected_p1);
}
TEST_CASE("day17 : puzzle part2", "[day17][input]") {
    CHECK(part2(inputs::day17) == tests::puzzle_expected_p2);
}
