#pragma once

#include <concepts>

namespace aoc {

// std::abs is not constexpr in libstdc++
template <std::signed_integral T>
[[nodiscard]] constexpr auto absolute(const T value) noexcept -> T {
    return value < 0 ? -value : value;
}

template <std::signed_integral T>
[[nodiscard]] constexpr auto sign(const T value) noexcept -> T {
    return static_cast<T>((value > 0) - (value < 0));
}

} // namespace aoc
