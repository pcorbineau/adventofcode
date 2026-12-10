#pragma once
#include <aoc/text.hpp>
#include <aoc2018/inputs/day05.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>

namespace aoc::y2018::day05 {

// Same unit type whatever the polarity
[[nodiscard]] constexpr auto lower(const char unit) -> char {
    return unit < 'a' ? static_cast<char>(unit - 'A' + 'a') : unit;
}

[[nodiscard]] constexpr auto react(std::ranges::input_range auto polymer) -> std::string {
    return std::ranges::fold_left(polymer, std::string{}, [](std::string units, const char unit) {
        if (not units.empty() and units.back() != unit and lower(units.back()) == lower(unit)) {
            units.pop_back();
        } else {
            units.push_back(unit);
        }
        return units;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ssize(react(strip(input)));
}

// Shortest polymer once every unit of one type is removed
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto polymer = react(strip(input));
    return std::ranges::min(
        std::views::iota('a', static_cast<char>('z' + 1))
        | std::views::transform([&](const char type) {
              return std::ssize(react(polymer | std::views::filter([type](const char unit) {
                                          return lower(unit) != type;
                                      })));
          })
    );
}

namespace tests {
inline constexpr auto input              = "dabAcCaCBAcCcaDA\n";
inline constexpr auto expected_result_p1 = Result{10};
inline constexpr auto expected_result_p2 = Result{4};

inline constexpr auto puzzle_expected_p1 = Result{10886};
inline constexpr auto puzzle_expected_p2 = Result{4684};
} // namespace tests

} // namespace aoc::y2018::day05
