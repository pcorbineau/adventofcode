#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day25.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>

namespace aoc::y2022::day25 {

inline constexpr auto digits = std::string_view{"=-012"};

[[nodiscard]] constexpr auto from_snafu(const std::string_view number) -> Result {
    return std::ranges::fold_left(number, Result{0}, [](const Result value, const char digit) {
        return (value * 5) + static_cast<Result>(digits.find(digit)) - 2;
    });
}

// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto to_snafu(const Result value) -> std::string {
    if (value == 0) { return ""; }
    return to_snafu((value + 2) / 5) + digits.at(static_cast<usize>((value + 2) % 5));
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return to_snafu(sum(lines(input) | std::views::transform(from_snafu)));
}

// Day 25 has no second puzzle: the last star comes from solving every other day
[[nodiscard]] constexpr auto part2([[maybe_unused]] const std::string_view input) -> Result {
    return 0;
}

namespace tests {
inline constexpr auto input              = R"(1=-0-2
12111
2=0=
21
2=01
111
20012
112
1=-1=
1-12
12
1=
122
)";
inline constexpr auto expected_result_p1 = std::string_view{"2=-1=0"};
inline constexpr auto expected_result_p2 = Result{0};

inline constexpr auto puzzle_expected_p1 = std::string_view{"2-0==21--=0==2201==2"};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2022::day25
