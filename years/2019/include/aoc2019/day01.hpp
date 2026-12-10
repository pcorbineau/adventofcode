#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2019/inputs/day01.hpp>

#include <ranges>
#include <string_view>

namespace aoc::y2019::day01 {

[[nodiscard]] constexpr auto fuel(const Result mass) noexcept -> Result { return (mass / 3) - 2; }

// NOLINTBEGIN(misc-no-recursion)
// Fuel of the module, then of the fuel itself, until it needs none
[[nodiscard]] constexpr auto total_fuel(const Result mass) noexcept -> Result {
    const auto needed = fuel(mass);
    return needed <= 0 ? 0 : needed + total_fuel(needed);
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(lines(input) | to_integer<Result> | std::views::transform(fuel));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(lines(input) | to_integer<Result> | std::views::transform(total_fuel));
}

namespace tests {
inline constexpr auto input              = R"(12
14
1969
100756
)";
inline constexpr auto expected_result_p1 = Result{34241};
inline constexpr auto expected_result_p2 = Result{51316};

inline constexpr auto puzzle_expected_p1 = Result{3182375};
inline constexpr auto puzzle_expected_p2 = Result{4770725};
} // namespace tests

} // namespace aoc::y2019::day01
