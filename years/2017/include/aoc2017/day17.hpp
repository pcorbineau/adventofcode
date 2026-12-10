#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day17.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day17 {

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    constexpr auto insertions = usize{2017};
    const auto     steps      = parse_integer<usize>(input);
    auto           position   = usize{0};
    auto           buffer     = std::vector<usize>{0};
    std::ranges::for_each(std::views::iota(usize{1}, insertions + 1), [&](const usize value) {
        position = ((position + steps) % value) + 1;
        buffer.insert(buffer.begin() + static_cast<isize>(position), value);
    });
    return static_cast<Result>(buffer.at((position + 1) % buffer.size()));
}

// Only insertions right after 0 (always at index 0) matter: track the position
// and jump over the runs of insertions that do not wrap around the buffer
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const usize            insertions = 50'000'000
) -> Result {
    const auto steps    = parse_integer<usize>(input);
    auto       position = usize{0};
    auto       value    = usize{1}; // next value to insert, also the buffer size
    auto       after    = usize{0};
    repeat_until([&] {
        // Insertions from `position` staying below the end of the buffer
        const auto room   = value - position - 1;
        const auto plain  = std::min(room / steps, insertions + 1 - value);
        position         += plain * (steps + 1);
        value            += plain;
        if (value <= insertions) {
            position = ((position + steps) % value) + 1;
            if (position == 1) { after = value; }
            ++value;
        }
        return value > insertions;
    });
    return static_cast<Result>(after);
}

namespace tests {
inline constexpr auto input              = "3\n";
inline constexpr auto expected_result_p1 = Result{638};
inline constexpr auto insertions         = usize{2017};
inline constexpr auto expected_result_p2 = Result{1226};

inline constexpr auto puzzle_expected_p1 = Result{996};
inline constexpr auto puzzle_expected_p2 = Result{1898341};
} // namespace tests

} // namespace aoc::y2017::day17
