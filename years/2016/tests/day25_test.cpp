#include <aoc2016/day25.hpp>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <ranges>
#include <vector>

using namespace aoc;
using namespace aoc::y2016;
using namespace aoc::y2016::day25;

// Puzzle input exceeds constexpr limits: runtime only
TEST_CASE("day25 : puzzle part1", "[day25][input]") {
    CHECK(part1(inputs::day25) == tests::puzzle_expected_p1);
}
TEST_CASE("day25 : puzzle part2", "[day25][input]") {
    CHECK(part2(inputs::day25) == tests::puzzle_expected_p2);
}

TEST_CASE("day25 : clock signal", "[day25][input]") {
    auto machine = assembunny::Machine{
        .program   = assembunny::parse_program(inputs::day25),
        .registers = {part1(inputs::day25), 0, 0, 0},
    };
    const auto signal = std::views::iota(0, 20)
                      | std::views::transform([&](int) { return machine.run().value_or(-1); })
                      | std::ranges::to<std::vector>();
    CHECK(std::ranges::all_of(std::views::enumerate(signal), [](const auto& indexed) {
        const auto [index, bit] = indexed;
        return bit == index % 2;
    }));
}
