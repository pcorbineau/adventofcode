#pragma once
#include <aoc/text.hpp>
#include <aoc2024/inputs/day25.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2024::day25 {

// Schematics without their newlines
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<std::string> {
    return input
         | std::views::split(std::string_view{"\n\n"})
         | to_string_view
         | std::views::transform([](const std::string_view block) {
               return lines(block) | std::views::join | std::ranges::to<std::string>();
           })
         | std::views::filter([](const std::string& schematic) { return not schematic.empty(); })
         | std::ranges::to<std::vector>();
}

// Locks start with a full row, keys with an empty one: a pair fits when no cell is in both
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto schematics = parse_input(input);
    const auto is_lock    = [](const std::string& schematic) { return schematic.front() == '#'; };
    const auto locks = schematics | std::views::filter(is_lock) | std::ranges::to<std::vector>();
    const auto keys  = schematics
                    | std::views::filter([&](const std::string& s) { return not is_lock(s); })
                    | std::ranges::to<std::vector>();
    return static_cast<Result>(
        std::ranges::count_if(std::views::cartesian_product(locks, keys), [](const auto& pair) {
            const auto& [lock, key] = pair;
            return std::ranges::none_of(std::views::zip(lock, key), [](const auto& cells) {
                return std::get<0>(cells) == '#' and std::get<1>(cells) == '#';
            });
        })
    );
}

// Day 25 has no second puzzle: the last star is awarded for completing all the others
[[nodiscard]] constexpr auto part2(const std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto input              = R"(#####
.####
.####
.####
.#.#.
.#...
.....

#####
##.##
.#.##
...##
...#.
...#.
.....

.....
#....
#....
#...#
#.#.#
#.###
#####

.....
.....
#.#..
###..
###.#
###.#
#####

.....
.....
.....
#....
#.#..
#.#.#
#####
)";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{0};

inline constexpr auto puzzle_expected_p1 = Result{3021};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2024::day25
