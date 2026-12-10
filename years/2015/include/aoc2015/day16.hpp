#pragma once
#include <aoc/text.hpp>
#include <aoc2015/inputs/day16.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <utility>

namespace aoc::y2015::day16 {

// clang-format off
inline constexpr auto ticker_tape = std::to_array<std::pair<std::string_view, Result>>({
    {"children", 3}, {"cats", 7},  {"samoyeds", 2}, {"pomeranians", 3}, {"akitas", 0},
    {"vizslas", 0},  {"goldfish", 5}, {"trees", 3}, {"cars", 2},        {"perfumes", 1},
});
// clang-format on

// Number of the first Sue whose every known compound `matches(compound, count, expected)`
[[nodiscard]] constexpr auto find_sue(
    const std::string_view input,
    auto                   matches
) -> Result {
    constexpr auto separator = std::string_view{": "};
    const auto     is_match  = [&](const std::string_view line) {
        const auto compounds = line.substr(line.find(separator) + separator.size());
        return std::ranges::all_of(split(compounds, ','), [&](const std::string_view field) {
            const auto compound = strip(field.substr(0, field.find(':')));
            const auto count
                = parse_integer<Result>(field.substr(field.find(separator) + separator.size()));
            const auto expected = std::ranges::find(
                                      ticker_tape,
                                      compound,
                                      &std::pair<std::string_view, Result>::first
            )
                                      ->second;
            return matches(compound, count, expected);
        });
    };
    auto       sues = lines(input);
    const auto sue  = *std::ranges::find_if(sues, is_match);
    return parse_integer<Result>(sue.substr(std::string_view{"Sue "}.size()));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return find_sue(input, [](std::string_view, const Result count, const Result expected) {
        return count == expected;
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return find_sue(
        input,
        [](const std::string_view compound, const Result count, const Result expected) {
            if (compound == "cats" or compound == "trees") { return count > expected; }
            if (compound == "pomeranians" or compound == "goldfish") { return count < expected; }
            return count == expected;
        }
    );
}

namespace tests {
inline constexpr auto input              = R"(Sue 1: cats: 8, trees: 4, goldfish: 4
Sue 2: children: 3, cats: 7, trees: 3
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{1};

inline constexpr auto puzzle_expected_p1 = Result{213};
inline constexpr auto puzzle_expected_p2 = Result{323};
} // namespace tests

} // namespace aoc::y2015::day16
