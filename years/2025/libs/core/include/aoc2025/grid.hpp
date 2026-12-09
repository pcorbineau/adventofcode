#pragma once

#include <aoc2025/core.hpp>
#include <aoc2025/point.hpp>
#include <aoc2025/types.hpp>

#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc2025 {

// Rectangular grid of characters, row-major
struct Grid {
    isize       width;
    isize       height;
    std::string cells;

    [[nodiscard]] constexpr auto contains(const Point<isize> point) const noexcept -> bool {
        return point.x >= 0 and point.y >= 0 and point.x < width and point.y < height;
    }

    [[nodiscard]] constexpr auto point_of(const isize index) const noexcept -> Point<isize> {
        return {.x = index % width, .y = index / width};
    }

    [[nodiscard]] constexpr auto at(const Point<isize> point) const -> char {
        return cells.at(static_cast<usize>((point.y * width) + point.x));
    }

    [[nodiscard]] constexpr auto at(const Point<isize> point) -> char& {
        return cells.at(static_cast<usize>((point.y * width) + point.x));
    }

    [[nodiscard]] constexpr auto points() const {
        return std::views::iota(isize{0}, width * height)
             | std::views::transform([this](const isize index) { return point_of(index); });
    }
};

[[nodiscard]] constexpr auto parse_grid(const std::string_view input) -> Grid {
    const auto rows = lines(input) | std::ranges::to<std::vector>();
    return {
        .width  = std::ssize(rows.front()),
        .height = std::ssize(rows),
        .cells  = rows | std::views::join | std::ranges::to<std::string>(),
    };
}

// clang-format off
inline constexpr auto neighbours = std::to_array<Point<isize>>({
    {.x = -1, .y = -1}, {.x = 0, .y = -1}, {.x = 1, .y = -1},
    {.x = -1, .y = 0},                     {.x = 1, .y = 0},
    {.x = -1, .y = 1},  {.x = 0, .y = 1},  {.x = 1, .y = 1},
});
// clang-format on

} // namespace aoc2025
