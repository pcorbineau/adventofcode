#pragma once

#include <aoc/math.hpp>

#include <format>

namespace aoc {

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

// (x, y) -> (-y, x)
template <typename T>
[[nodiscard]] constexpr auto quarter_turn(const Point<T>& point) noexcept -> Point<T> {
    return {.x = -point.y, .y = point.x};
}

// |x| + |y|
template <typename T>
[[nodiscard]] constexpr auto manhattan(const Point<T>& offset) noexcept -> T {
    return absolute(offset.x) + absolute(offset.y);
}

} // namespace aoc

template <typename T>
struct std::formatter<aoc::Point<T>> {
    static constexpr auto parse(std::format_parse_context& context) noexcept {
        return context.begin();
    }

    static auto format(
        const aoc::Point<T>& point,
        std::format_context& context
    ) {
        return std::format_to(context.out(), "{},{}", point.x, point.y);
    }
};
