#include <aoc2017/day21.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2017;
using namespace aoc::y2017::day21;

static_assert(
    part1(
        tests::input,
        tests::iterations
    )
    == tests::expected_result_p1
);

TEST_CASE("day21 : part1", "[day21]") {
    CHECK(part1(tests::input, tests::iterations) == tests::expected_result_p1);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day21 : puzzle input", "[day21][input]") {
    CHECK(part1(inputs::day21) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day21) == tests::puzzle_expected_p2);
}
