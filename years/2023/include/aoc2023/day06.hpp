#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day06.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2023::day06 {

// Ways to hold the button for `time` ms and travel further than `record`
[[nodiscard]] constexpr auto ways_to_win(
    const Result time,
    const Result record
) -> Result {
    const auto holds = std::views::iota(Result{0}, (time / 2) + 1);
    const auto first = *std::ranges::partition_point(holds, [&](const Result hold) {
        return hold * (time - hold) <= record;
    });
    return time - (2 * first) + 1;
}

[[nodiscard]] constexpr auto numbers(const std::string_view line) -> std::vector<Result> {
    return split(line.substr(line.find(':') + 1), ' ')
         | to_integer<Result>
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto rows = lines(input) | std::ranges::to<std::vector>();
    return product(
        std::views::zip_transform(ways_to_win, numbers(rows.at(0)), numbers(rows.at(1)))
    );
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto value = [](const std::string_view line) {
        return parse_integer<Result>(
            line
            | std::views::filter([](const char c) { return c >= '0' and c <= '9'; })
            | std::ranges::to<std::string>()
        );
    };
    const auto rows = lines(input) | std::ranges::to<std::vector>();
    return ways_to_win(value(rows.at(0)), value(rows.at(1)));
}

namespace tests {
inline constexpr auto input              = R"(Time:      7  15   30
Distance:  9  40  200
)";
inline constexpr auto expected_result_p1 = Result{288};
inline constexpr auto expected_result_p2 = Result{71503};

inline constexpr auto puzzle_expected_p1 = Result{5133600};
inline constexpr auto puzzle_expected_p2 = Result{40651271};
} // namespace tests

} // namespace aoc::y2023::day06
