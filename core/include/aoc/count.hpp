#pragma once

#include <aoc/types.hpp>

#include <concepts>

namespace aoc {

// Number of the `calls` successive calls of `predicate()` that return true
// (a plain loop: hot paths with side effects, where views are too slow in Debug)
template <std::predicate F>
[[nodiscard]] constexpr auto count_true(
    const usize calls,
    F           predicate
) -> usize {
    auto count = usize{0};
    for (usize call = 0; call < calls; ++call) {
        if (predicate()) { ++count; }
    }
    return count;
}

// Calls `step()` `calls` times (a plain loop, for hot paths)
template <std::invocable F>
constexpr auto repeat_n(
    const usize calls,
    F           step
) -> void {
    for (usize call = 0; call < calls; ++call) { step(); }
}

// Number of calls of `step()` up to the first one returning true, included
template <std::predicate F>
[[nodiscard]] constexpr auto count_until(F step) -> usize {
    auto count = usize{1};
    while (not step()) { ++count; }
    return count;
}

} // namespace aoc
