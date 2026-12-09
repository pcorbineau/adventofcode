#include <aoc2017/day14.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day14;

static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day14 : part1", "[day14]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day14 : part2", "[day14]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Uncomment once the puzzle answers are known (see tests::puzzle_expected_p1/p2)
// TEST_CASE("day14 : puzzle input", "[day14][input]") {
//   CHECK(part1(inputs::day14) == tests::puzzle_expected_p1);
//   CHECK(part2(inputs::day14) == tests::puzzle_expected_p2);
// }
