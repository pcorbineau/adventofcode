#include <aoc/assert.hpp>
#include <aoc2015/day07.hpp>

#include <catch2/catch_test_macros.hpp>

using namespace aoc;
using namespace aoc::y2015;
using namespace aoc::y2015::day07;

AOC_STATIC_ASSERT(
    std::ranges::all_of(
        tests::expected_signals,
        [](const auto& expected) {
            return signal(tests::input, wire_index(expected.first)) == expected.second;
        }
    )
);

TEST_CASE("day07 : signals", "[day07]") {
    CHECK(
        std::ranges::all_of(
            tests::expected_signals,
            [](const auto& expected) {
                return signal(tests::input, wire_index(expected.first)) == expected.second;
            }
        )
        == true
    );
}

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day07 : puzzle input", "[day07][input]") {
    CHECK(part1(inputs::day07) == tests::puzzle_expected_p1);
    CHECK(part2(inputs::day07) == tests::puzzle_expected_p2);
}
