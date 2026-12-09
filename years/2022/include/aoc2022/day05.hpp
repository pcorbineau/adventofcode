#pragma once
#include <aoc/core.hpp>
#include <aoc/extract_integers.hpp>
#include <aoc2022/inputs/day05.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2022::day05 {

// Crates of each stack, bottom first
using Stacks = std::vector<std::string>;

[[nodiscard]] constexpr auto parse_stacks(const std::string_view drawing) -> Stacks {
    auto rows = lines(drawing) | std::ranges::to<std::vector>();
    rows.pop_back(); // stack numbers
    std::ranges::reverse(rows);
    const auto count = (std::ranges::max(rows, {}, &std::string_view::size).size() + 1) / 4;
    return std::views::iota(usize{0}, count)
         | std::views::transform([&](const usize stack) {
               return rows
                    | std::views::transform([stack](const std::string_view row) {
                          const auto column = (4 * stack) + 1;
                          return column < row.size() ? row.at(column) : ' ';
                      })
                    | std::views::filter([](const char crate) { return crate != ' '; })
                    | std::ranges::to<std::string>();
           })
         | std::ranges::to<Stacks>();
}

// Top crates once every move is done; `reversed` when crates move one at a time
[[nodiscard]] constexpr auto top_crates(
    const std::string_view input,
    const bool             reversed
) -> std::string {
    const auto separator = input.find("\n\n");
    auto       stacks    = parse_stacks(input.substr(0, separator));
    std::ranges::for_each(lines(input.substr(separator)), [&](const std::string_view line) {
        const auto move   = extract_integers<isize>(line);
        auto&      source = stacks.at(static_cast<usize>(move.at(1) - 1));
        auto&      target = stacks.at(static_cast<usize>(move.at(2) - 1));
        auto       crates = source.substr(source.size() - static_cast<usize>(move.at(0)));
        source.resize(source.size() - crates.size());
        if (reversed) { std::ranges::reverse(crates); }
        target += crates;
    });
    return stacks
         | std::views::transform([](const std::string& stack) { return stack.back(); })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return top_crates(input, true);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return top_crates(input, false);
}

namespace tests {
inline constexpr auto input              = R"(    [D]
[N] [C]
[Z] [M] [P]
 1   2   3

move 1 from 2 to 1
move 3 from 1 to 3
move 2 from 2 to 1
move 1 from 1 to 2
)";
inline constexpr auto expected_result_p1 = std::string_view{"CMZ"};
inline constexpr auto expected_result_p2 = std::string_view{"MCD"};

inline constexpr auto puzzle_expected_p1 = std::string_view{"SBPQRSCDF"};
inline constexpr auto puzzle_expected_p2 = std::string_view{"RGLVRCQSB"};
} // namespace tests

} // namespace aoc::y2022::day05
