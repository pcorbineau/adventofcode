#include <aoc2018/day11.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2018;
using namespace aoc::y2018::day11;

// The 300x300 grid exceeds constexpr limits: runtime only

TEST_CASE("day11 : part1", "[day11]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
    CHECK(part1(tests::input_42) == tests::expected_42_p1);
}
TEST_CASE("day11 : part2", "[day11]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}
TEST_CASE("day11 : part2 serial 42", "[day11]") {
    CHECK(part2(tests::input_42) == tests::expected_42_p2);
}

TEST_CASE("day11 : puzzle input", "[day11][input]") {
    CHECK(part1(inputs::day11) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day11) == tests::puzzle_expected_p2);
}
