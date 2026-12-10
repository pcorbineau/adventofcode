#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2025/inputs/day05.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2025::day05 {

struct Range {
    Result first;
    Result last;

    constexpr auto operator<=>(const Range&) const = default;
};

struct Inventory {
    std::vector<Range>  fresh;
    std::vector<Result> ingredients;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Inventory {
    const auto separator = input.find("\n\n");
    return {
        .fresh = lines(input.substr(0, separator))
               | std::views::transform([](const std::string_view range) {
                     const auto dash = range.find('-');
                     return Range{
                         .first = parse_integer<Result>(range.substr(0, dash)),
                         .last  = parse_integer<Result>(range.substr(dash + 1)),
                     };
                 })
               | std::ranges::to<std::vector>(),
        .ingredients
        = lines(input.substr(separator)) | to_integer<Result> | std::ranges::to<std::vector>(),
    };
}

// Sorted, disjoint and non adjacent ranges covering the same IDs
[[nodiscard]] constexpr auto merged(std::vector<Range> ranges) -> std::vector<Range> {
    std::ranges::sort(ranges);
    return std::ranges::fold_left(ranges, std::vector<Range>{}, [](auto merged, const Range range) {
        if (merged.empty() or merged.back().last + 1 < range.first) {
            merged.push_back(range);
        } else {
            merged.back().last = std::max(merged.back().last, range.last);
        }
        return merged;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto [fresh, ingredients] = parse_input(input);
    return std::ranges::count_if(ingredients, [&](const Result id) {
        return std::ranges::any_of(fresh, [&](const Range range) {
            return range.first <= id and id <= range.last;
        });
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(merged(parse_input(input).fresh) | std::views::transform([](const Range range) {
                   return range.last - range.first + 1;
               }));
}

namespace tests {
inline constexpr auto input           = R"(3-5
10-14
16-20
12-18

1
5
8
11
17
32
)";
inline constexpr auto expected_merged = std::array{
    Range{.first = 3, .last = 5},
    Range{.first = 10, .last = 20},
};
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{14};

inline constexpr auto puzzle_expected_p1 = Result{529};
inline constexpr auto puzzle_expected_p2 = Result{344260049617193};
} // namespace tests

} // namespace aoc::y2025::day05
