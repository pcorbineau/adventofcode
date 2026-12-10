#pragma once
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day03.hpp>

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day03 {

using Pos = Point<Result>;

[[nodiscard]] constexpr auto step(const char arrow) noexcept -> Pos {
    switch (arrow) {
    case '^': return {.x = 0, .y = -1};
    case 'v': return {.x = 0, .y = 1};
    case '<': return {.x = -1, .y = 0};
    default:  return {.x = 1, .y = 0};
    }
}

// Houses visited by a santa following every `stride`-th arrow from `offset`
[[nodiscard]] constexpr auto visited(
    const std::string_view arrows,
    const usize            offset,
    const usize            stride
) -> std::vector<Pos> {
    auto houses = std::vector<Pos>{Pos{}};
    std::ranges::copy(
        arrows
            | std::views::drop(offset)
            | std::views::stride(stride)
            | std::views::transform(step),
        std::back_inserter(houses)
    );
    std::partial_sum(houses.begin(), houses.end(), houses.begin());
    return houses;
}

[[nodiscard]] constexpr auto count_houses(
    const std::string_view input,
    const usize            santas
) -> Result {
    const auto arrows = strip(input);
    auto       houses
        = std::views::iota(usize{0}, santas)
        | std::views::transform([&](const usize santa) { return visited(arrows, santa, santas); })
        | std::views::join
        | std::ranges::to<std::vector>();
    std::ranges::sort(houses);
    return std::ranges::distance(houses.begin(), std::ranges::unique(houses).begin());
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_houses(input, 1);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_houses(input, 2);
}

namespace tests {
inline constexpr auto input              = "^>v<";
inline constexpr auto expected_result_p1 = Result{4};
inline constexpr auto expected_result_p2 = Result{3};

inline constexpr auto puzzle_expected_p1 = Result{2081};
inline constexpr auto puzzle_expected_p2 = Result{2341};
} // namespace tests

} // namespace aoc::y2015::day03
