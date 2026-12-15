#include <aoc/assert.hpp>
#include <aoc2015/day21.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day21;

AOC_STATIC_ASSERT(player_wins(
    tests::player,
    tests::boss
));

TEST_CASE("day21 : fight", "[day21]") {
    CHECK(player_wins(tests::player, tests::boss));
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day21 : puzzle input", "[day21][input]") {
    CHECK(part1(inputs::day21) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day21) == tests::puzzle_expected_p2);
}
