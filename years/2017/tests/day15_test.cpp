#include <aoc2017/day15.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day15;

static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day15 : part1", "[day15]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day15 : part2", "[day15]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Uncomment once the puzzle answers are known (see tests::puzzle_expected_p1/p2)
// TEST_CASE("day15 : puzzle input", "[day15][input]") {
//   CHECK(part1(inputs::day15) == tests::puzzle_expected_p1);
//   CHECK(part2(inputs::day15) == tests::puzzle_expected_p2);
// }
