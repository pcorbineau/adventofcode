#pragma once

#include <aoc/point.hpp>

namespace aoc {

// |x| + |y|, constexpr unlike std::abs
template <typename T>
[[nodiscard]] constexpr auto manhattan(const Point<T>& offset) noexcept -> T {
    return (offset.x < 0 ? -offset.x : offset.x) + (offset.y < 0 ? -offset.y : offset.y);
}

} // namespace aoc
