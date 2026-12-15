#include <aoc/assert.hpp>
#include <aoc2015/day22.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day22;

AOC_STATIC_ASSERT(
    least_mana(
        tests::boss_hp_1,
        8,
        10,
        250,
        false
    )
    == tests::expected_mana_1
);
AOC_STATIC_ASSERT(
    least_mana(
        tests::boss_hp_2,
        8,
        10,
        250,
        false
    )
    == tests::expected_mana_2
);

TEST_CASE("day22 : first fight", "[day22]") {
    CHECK(least_mana(tests::boss_hp_1, 8, 10, 250, false) == tests::expected_mana_1);
}
TEST_CASE("day22 : second fight", "[day22]") {
    CHECK(least_mana(tests::boss_hp_2, 8, 10, 250, false) == tests::expected_mana_2);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day22 : puzzle input", "[day22][input]") {
    CHECK(part1(inputs::day22) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day22) == tests::puzzle_expected_p2);
}
