#pragma once
#include <aoc/core.hpp>
#include <aoc/number_text.hpp>
#include <aoc2018/inputs/day11.hpp>

#include <algorithm>
#include <limits>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2018::day11 {

inline constexpr auto grid_size = isize{300};
inline constexpr auto stride    = grid_size + 1;

[[nodiscard]] constexpr auto power_level(
    const isize x,
    const isize y,
    const isize serial
) -> isize {
    const auto rack_id = x + 10;
    return ((((rack_id * y) + serial) * rack_id) / 100 % 10) - 5;
}

// Summed-area table: entry (x, y) holds the power of the cells up to (x, y), 1-indexed
[[nodiscard]] constexpr auto summed_area(const isize serial) -> std::vector<isize> {
    auto table = std::vector<isize>(usize(stride * stride));
    std::ranges::for_each(
        std::views::cartesian_product(
            std::views::iota(isize{1}, stride),
            std::views::iota(isize{1}, stride)
        ),
        [&](const auto& cell) {
            const auto [y, x]              = cell;
            table[usize((y * stride) + x)] = power_level(x, y, serial)
                                           + table[usize(((y - 1) * stride) + x)]
                                           + table[usize((y * stride) + x - 1)]
                                           - table[usize(((y - 1) * stride) + x - 1)];
        }
    );
    return table;
}

struct Square {
    isize power;
    isize x;
    isize y;
    isize size;
};

// Most powerful square of any size in `sizes`
[[nodiscard]] constexpr auto best_square(
    const std::vector<isize>& table,
    auto                      sizes
) -> Square {
    auto best = Square{.power = std::numeric_limits<isize>::min(), .x = 0, .y = 0, .size = 0};
    std::ranges::for_each(sizes, [&](const isize size) {
        const auto last = stride - size;
        std::ranges::for_each(std::views::iota(isize{0}, last), [&](const isize top) {
            const auto above = usize(top * stride);
            const auto below = usize((top + size) * stride);
            const auto width = usize(size);
            std::ranges::for_each(std::views::iota(usize{0}, usize(last)), [&](const usize left) {
                const auto power = table[below + left + width]
                                 - table[below + left]
                                 - table[above + left + width]
                                 + table[above + left];
                if (power > best.power) {
                    best = {.power = power, .x = isize(left) + 1, .y = top + 1, .size = size};
                }
            });
        });
    });
    return best;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    const auto square
        = best_square(summed_area(parse_integer<isize>(strip(input))), std::views::single(3));
    return number_text(square.x) + "," + number_text(square.y);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    const auto square = best_square(
        summed_area(parse_integer<isize>(strip(input))),
        std::views::iota(isize{1}, grid_size + 1)
    );
    return number_text(square.x) + "," + number_text(square.y) + "," + number_text(square.size);
}

namespace tests {
inline constexpr auto input              = "18\n";
inline constexpr auto expected_result_p1 = std::string_view{"33,45"};
inline constexpr auto expected_result_p2 = std::string_view{"90,269,16"};
inline constexpr auto input_42           = "42\n";
inline constexpr auto expected_42_p1     = std::string_view{"21,61"};
inline constexpr auto expected_42_p2     = std::string_view{"232,251,12"};

inline constexpr auto puzzle_expected_p1 = std::string_view{"20,34"};
inline constexpr auto puzzle_expected_p2 = std::string_view{"90,57,15"};
} // namespace tests

} // namespace aoc::y2018::day11
