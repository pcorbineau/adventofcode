#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day24.hpp>

#include <algorithm>
#include <limits>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day24 {

inline constexpr Result none = std::numeric_limits<Result>::max();

// Least product of `count` weights from `first` (sorted descending) summing to `target`
// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto least_entanglement(
    const std::vector<Result>& weights,
    const usize                first,
    const usize                count,
    const Result               target
) -> Result {
    if (count == 0) { return target == 0 ? 1 : none; }
    return std::ranges::fold_left(
        std::views::iota(first, weights.size()) | std::views::filter([&](const usize i) {
            return weights.at(i) <= target and weights.at(i) * static_cast<Result>(count) >= target;
        }) | std::views::transform([&](const usize i) {
            const auto rest = least_entanglement(weights, i + 1, count - 1, target - weights.at(i));
            return rest == none ? none : weights.at(i) * rest;
        }),
        none,
        [](const Result lhs, const Result rhs) { return std::min(lhs, rhs); }
    );
}
// NOLINTEND(misc-no-recursion)

// The smallest first group with the least entanglement (assumes the rest can be balanced)
[[nodiscard]] constexpr auto balance(
    const std::string_view input,
    const Result           groups
) -> Result {
    auto weights = lines(input) | to_integer<Result> | std::ranges::to<std::vector>();
    std::ranges::sort(weights, std::ranges::greater{});
    const auto target        = sum(weights) / groups;
    auto       entanglements = std::views::iota(usize{1}, weights.size())
                       | std::views::transform([&](const usize count) {
                             return least_entanglement(weights, 0, count, target);
                         });
    return *std::ranges::find_if(entanglements, [](const Result entanglement) {
        return entanglement != none;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return balance(input, 3);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return balance(input, 4);
}

namespace tests {
inline constexpr auto input              = "1\n2\n3\n4\n5\n7\n8\n9\n10\n11\n";
inline constexpr auto expected_result_p1 = Result{99};
inline constexpr auto expected_result_p2 = Result{44};

inline constexpr auto puzzle_expected_p1 = Result{11266889531};
inline constexpr auto puzzle_expected_p2 = Result{77387711};
} // namespace tests

} // namespace aoc::y2015::day24
