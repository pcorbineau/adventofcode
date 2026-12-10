#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day13.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2023::day13 {

using Pattern = std::vector<std::string>;

[[nodiscard]] constexpr auto transposed(const Pattern& pattern) -> Pattern {
    return std::views::iota(usize{0}, pattern.front().size())
         | std::views::transform([&](const usize column) {
               return pattern
                    | std::views::transform([&](const std::string& row) { return row.at(column); })
                    | std::ranges::to<std::string>();
           })
         | std::ranges::to<std::vector>();
}

// Rows above the horizontal mirror with exactly `smudges` differences, 0 if none
[[nodiscard]] constexpr auto mirror(
    const Pattern& pattern,
    const isize    smudges
) -> Result {
    const auto rows       = std::ssize(pattern);
    const auto candidates = std::views::iota(isize{1}, rows);
    const auto mirror     = std::ranges::find_if(candidates, [&](const isize line) {
        return sum<isize>(
                   std::views::iota(isize{0}, std::min(line, rows - line))
                   | std::views::transform([&](const isize offset) {
                         return std::ranges::count_if(
                             std::views::zip(
                                 pattern.at(static_cast<usize>(line - 1 - offset)),
                                 pattern.at(static_cast<usize>(line + offset))
                             ),
                             [](const auto& cells) {
                                 return std::get<0>(cells) != std::get<1>(cells);
                             }
                         );
                     })
               )
            == smudges;
    });
    return mirror == std::ranges::end(candidates) ? 0 : *mirror;
}

[[nodiscard]] constexpr auto solve(
    const std::string_view input,
    const isize            smudges
) -> Result {
    return sum(
        input
        | std::views::split(std::string_view{"\n\n"})
        | to_string_view
        | std::views::transform([&](const std::string_view block) {
              const auto pattern = lines(block) | std::ranges::to<std::vector<std::string>>();
              return (100 * mirror(pattern, smudges)) + mirror(transposed(pattern), smudges);
          })
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return solve(input, 0);
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return solve(input, 1);
}

namespace tests {
inline constexpr auto input              = R"(#.##..##.
..#.##.#.
##......#
##......#
..#.##.#.
..##..##.
#.#.##.#.

#...##..#
#....#..#
..##..###
#####.##.
#####.##.
..##..###
#....#..#
)";
inline constexpr auto expected_result_p1 = Result{405};
inline constexpr auto expected_result_p2 = Result{400};

inline constexpr auto puzzle_expected_p1 = Result{43614};
inline constexpr auto puzzle_expected_p2 = Result{36771};
} // namespace tests

} // namespace aoc::y2023::day13
