#pragma once

#include <aoc/grid.hpp>
#include <aoc/point.hpp>
#include <aoc/types.hpp>

#include <array>

namespace aoc {

// Up, right, down, left: turning right is the next one
inline constexpr auto orthogonal = std::to_array<Point<isize>>({
    {.x = 0, .y = -1},
    {.x = 1, .y = 0},
    {.x = 0, .y = 1},
    {.x = -1, .y = 0},
});

// Index of `point` in `grid.cells`
[[nodiscard]] constexpr auto cell_index(
    const Grid&        grid,
    const Point<isize> point
) noexcept -> usize {
    return static_cast<usize>((point.y * grid.width) + point.x);
}

} // namespace aoc
