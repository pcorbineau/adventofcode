#pragma once
#include <aoc/core.hpp>
#include <aoc2024/inputs/day02.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day02 {

using Report = std::vector<Result>;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Report> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               return split(line, ' ') | to_integer<Result> | std::ranges::to<std::vector>();
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto is_safe(const Report& report) -> bool {
    const auto in_range = [](const Result low, const Result high) {
        return [=](const auto& pair) {
            const auto [a, b] = pair;
            return b - a >= low and b - a <= high;
        };
    };
    const auto steps = report | std::views::adjacent<2>;
    return std::ranges::all_of(steps, in_range(1, 3))
        or std::ranges::all_of(steps, in_range(-3, -1));
}

// Safe once one level is removed
[[nodiscard]] constexpr auto is_tolerable(const Report& report) -> bool {
    return std::ranges::any_of(std::views::iota(usize{0}, report.size()), [&](const usize skip) {
        return is_safe(
            std::views::enumerate(report)
            | std::views::filter([&](const auto& entry) {
                  return static_cast<usize>(std::get<0>(entry)) != skip;
              })
            | std::views::values
            | std::ranges::to<std::vector>()
        );
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::count_if(parse_input(input), is_safe);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::count_if(parse_input(input), is_tolerable);
}

namespace tests {
inline constexpr auto input              = R"(7 6 4 2 1
1 2 7 8 9
9 7 6 2 1
1 3 2 4 5
8 6 4 4 1
1 3 6 7 9
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{4};

inline constexpr auto puzzle_expected_p1 = Result{686};
inline constexpr auto puzzle_expected_p2 = Result{717};
} // namespace tests

} // namespace aoc::y2024::day02
