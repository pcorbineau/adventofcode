#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day03.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day03 {

[[nodiscard]] constexpr auto priority(const char item) noexcept -> Result {
    return item >= 'a' ? item - 'a' + 1 : item - 'A' + 27;
}

// Priority of the item found in every one of `groups`
[[nodiscard]] constexpr auto common_priority(const std::vector<std::string_view>& groups)
    -> Result {
    // NOLINTNEXTLINE(readability-qualified-auto): the iterator is a class on MSVC
    const auto item = std::ranges::find_if(groups.front(), [&](const char candidate) {
        return std::ranges::all_of(groups | std::views::drop(1), [&](const std::string_view group) {
            return group.contains(candidate);
        });
    });
    return priority(*item);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(lines(input) | std::views::transform([](const std::string_view line) {
                   const auto half = line.size() / 2;
                   return common_priority({line.substr(0, half), line.substr(half)});
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(lines(input) | std::views::chunk(3) | std::views::transform([](const auto group) {
                   return common_priority(group | std::ranges::to<std::vector<std::string_view>>());
               }));
}

namespace tests {
inline constexpr auto input              = R"(vJrwpWtwJgWrhcsFMMfFFhFp
jqHRNqRjqzjGDLGLrsFMfFZSrLrFZsSL
PmmdzqPrVvPwwTWBwg
wMqvLMZHhHMvwLHjbvcjnnSBnvTQFn
ttgJtRGJQctTZtZT
CrZsJsPPZsGzwwsLwLmpwMDw
)";
inline constexpr auto expected_result_p1 = Result{157};
inline constexpr auto expected_result_p2 = Result{70};

inline constexpr auto puzzle_expected_p1 = Result{7824};
inline constexpr auto puzzle_expected_p2 = Result{2798};
} // namespace tests

} // namespace aoc::y2022::day03
