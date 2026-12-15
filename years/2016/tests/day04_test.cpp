#include <aoc/assert.hpp>
#include <aoc2016/day04.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day04;

AOC_STATIC_ASSERT(part1(tests::input) == tests::expected_result_p1);
AOC_STATIC_ASSERT(decrypt(parse_room(tests::encrypted_room)) == tests::decrypted_room);

TEST_CASE("day04 : example 1", "[day04]") {
    CHECK(part1(tests::input) == tests::expected_result_p1);
}
TEST_CASE("day04 : example 2", "[day04]") {
    CHECK(decrypt(parse_room(tests::encrypted_room)) == tests::decrypted_room);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day04 : puzzle part1", "[day04][input]") {
    CHECK(part1(inputs::day04) == tests::puzzle_expected_p1);
}
TEST_CASE("day04 : puzzle part2", "[day04][input]") {
    CHECK(part2(inputs::day04) == tests::puzzle_expected_p2);
}
