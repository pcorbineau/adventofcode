#pragma once
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day03.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day03 {

// Ring of the spiral holding `square` (ring k ends with (2k+1)^2)
[[nodiscard]] constexpr auto ring_of(const Result square) -> Result {
    return *std::ranges::find_if(std::views::iota(Result{0}), [square](const Result ring) {
        return ((2 * ring) + 1) * ((2 * ring) + 1) >= square;
    });
}

// Position of `square`, 1 at the origin, 2 to its right, then counterclockwise
[[nodiscard]] constexpr auto position_of(const Result square) -> Point<Result> {
    const auto ring = ring_of(square);
    if (ring == 0) { return {.x = 0, .y = 0}; }
    const auto offset = square - (((2 * ring) - 1) * ((2 * ring) - 1)) - 1;
    const auto along  = offset % (2 * ring);
    switch (offset / (2 * ring)) {
    case 0:  return {.x = ring, .y = 1 - ring + along};
    case 1:  return {.x = ring - 1 - along, .y = ring};
    case 2:  return {.x = -ring, .y = ring - 1 - along};
    default: return {.x = 1 - ring + along, .y = -ring};
    }
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto position = position_of(parse_integer<Result>(input));
    return std::max(position.x, -position.x) + std::max(position.y, -position.y);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto target = parse_integer<Result>(input);
    auto       values = std::vector<Result>{1};
    repeat_until([&] {
        const auto position = position_of(std::ssize(values) + 1);
        const auto value    = sum(
            std::views::iota(usize{0}, values.size())
            | std::views::filter([&](const usize index) {
                  const auto delta = position_of(static_cast<Result>(index) + 1) - position;
                  return delta.x >= -1 and delta.x <= 1 and delta.y >= -1 and delta.y <= 1;
              })
            | std::views::transform([&](const usize index) { return values.at(index); })
        );
        values.push_back(value);
        return value > target;
    });
    return values.back();
}

namespace tests {
inline constexpr auto input_p1           = "1024\n";
inline constexpr auto expected_result_p1 = Result{31};
inline constexpr auto input_p2           = "800\n";
inline constexpr auto expected_result_p2 = Result{806};

inline constexpr auto puzzle_expected_p1 = Result{552};
inline constexpr auto puzzle_expected_p2 = Result{330785};
} // namespace tests

} // namespace aoc::y2017::day03
