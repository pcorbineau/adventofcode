#include <aoc2017/day21.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day21;

static_assert(part1(tests::input) == tests::expected_result_p1);
static_assert(part2(tests::input) == tests::expected_result_p2);

TEST_CASE("day21 : part1", "[day21]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day21 : part2", "[day21]") {
    CHECK(part2(tests::input) == tests::expected_result_p2);
}

// Uncomment once the puzzle answers are known (see tests::puzzle_expected_p1/p2)
// TEST_CASE("day21 : puzzle input", "[day21][input]") {
//   CHECK(part1(inputs::day21) == tests::puzzle_expected_p1);
//   CHECK(part2(inputs::day21) == tests::puzzle_expected_p2);
// }
