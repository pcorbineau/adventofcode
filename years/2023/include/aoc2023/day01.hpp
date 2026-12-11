#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day01.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day01 {

inline constexpr auto words = std::to_array<std::string_view>(
    {"one", "two", "three", "four", "five", "six", "seven", "eight", "nine"}
);

[[nodiscard]] constexpr auto digit_at(
    const std::string_view line,
    const usize            index,
    const bool             spelled
) -> std::optional<Result> {
    const auto c = line.at(index);
    if (c >= '0' and c <= '9') { return c - '0'; }
    if (not spelled) { return std::nullopt; }
    // NOLINTNEXTLINE(readability-qualified-auto): the iterator is a class on MSVC
    const auto word = std::ranges::find_if(words, [&](const std::string_view w) {
        return line.substr(index).starts_with(w);
    });
    if (word == words.end()) { return std::nullopt; }
    return std::ranges::distance(words.begin(), word) + 1;
}

[[nodiscard]] constexpr auto calibration(
    const std::string_view line,
    const bool             spelled
) -> Result {
    const auto digits
        = std::views::iota(usize{0}, line.size())
        | std::views::transform([&](const usize i) { return digit_at(line, i, spelled); })
        | std::views::filter([](const auto& d) { return d.has_value(); })
        | std::views::transform([](const auto& d) { return *d; })
        | std::ranges::to<std::vector>();
    return (digits.front() * 10) + digits.back();
}

[[nodiscard]] constexpr auto solve(
    const std::string_view input,
    const bool             spelled
) -> Result {
    return sum(lines(input) | std::views::transform([&](const std::string_view line) {
                   return calibration(line, spelled);
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return solve(input, false);
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return solve(input, true);
}

namespace tests {
inline constexpr auto input              = R"(1abc2
pqr3stu8vwx
a1b2c3d4e5f
treb7uchet
)";
inline constexpr auto input_p2           = R"(two1nine
eightwothree
abcone2threexyz
xtwone3four
4nineeightseven2
zoneight234
7pqrstsixteen
)";
inline constexpr auto expected_result_p1 = Result{142};
inline constexpr auto expected_result_p2 = Result{281};

inline constexpr auto puzzle_expected_p1 = Result{54644};
inline constexpr auto puzzle_expected_p2 = Result{53348};
} // namespace tests

} // namespace aoc::y2023::day01
