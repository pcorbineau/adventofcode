#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <utility>

namespace aoc {

template <
    std::ranges::forward_range R,
    typename T>
[[nodiscard]] constexpr auto index_of(
    const R& rng,
    const T& value
) -> usize {
    const auto it = std::ranges::find(rng, value);
    return static_cast<usize>(std::ranges::distance(std::ranges::begin(rng), it));
}

template <typename T = Result>
[[nodiscard]] constexpr auto sum(std::ranges::input_range auto&& rng) -> T {
    return std::ranges::fold_left(
        std::forward<decltype(rng)>(rng),
        T{0},
        [](const T acc, const auto x) { return acc + static_cast<T>(x); }
    );
}

template <typename T = Result>
[[nodiscard]] constexpr auto product(std::ranges::input_range auto&& rng) -> T {
    return std::ranges::fold_left(std::forward<decltype(rng)>(rng), T{1}, std::multiplies{});
}

} // namespace aoc
