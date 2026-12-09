#pragma once

namespace aoc2025 {

// A 2D point, or a displacement between two points
template <typename T>
struct Point {
    T x;
    T y;

    constexpr auto operator<=>(const Point&) const = default;

    [[nodiscard]] friend constexpr auto operator+(
        const Point& lhs,
        const Point& rhs
    ) noexcept -> Point {
        return {.x = lhs.x + rhs.x, .y = lhs.y + rhs.y};
    }

    [[nodiscard]] friend constexpr auto operator-(
        const Point& lhs,
        const Point& rhs
    ) noexcept -> Point {
        return {.x = lhs.x - rhs.x, .y = lhs.y - rhs.y};
    }
};

} // namespace aoc2025
