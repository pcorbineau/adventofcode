#include <aoc2019/day25.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2019;
using namespace aoc::y2019::day25;

static_assert(parse_room(tests::room).name == tests::expected_room_name);
static_assert(parse_room(tests::room).doors.size() == tests::expected_doors);
static_assert(parse_room(tests::room).items.front() == tests::expected_item);
static_assert(password(tests::win) == tests::expected_password);

TEST_CASE("day25 : example 1", "[day25]") {
    CHECK(parse_room(tests::room).name == tests::expected_room_name);
}
TEST_CASE("day25 : example 2", "[day25]") {
    CHECK(parse_room(tests::room).doors.size() == tests::expected_doors);
}
TEST_CASE("day25 : example 3", "[day25]") {
    CHECK(parse_room(tests::room).items.front() == tests::expected_item);
}
TEST_CASE("day25 : example 4", "[day25]") {
    CHECK(password(tests::win) == tests::expected_password);
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day25 : puzzle input", "[day25][input]") {
    CHECK(part1(inputs::day25) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day25) == tests::puzzle_expected_p2);
}
