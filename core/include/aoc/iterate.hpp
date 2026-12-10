#pragma once

#include <aoc/types.hpp>

#include <concepts>
#include <functional>

namespace aoc {

// Calls `step` until it returns true
template <std::invocable F>
constexpr auto repeat_until(F step) -> void {
    while (not std::invoke(step)) {}
}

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

struct Cycle {
    usize start;  // steps before entering the cycle
    usize length; // steps of one loop
};

// Cycle reached by iterating `next` from `initial` (Brent's algorithm, no storage)
template <
    typename T,
    std::invocable<const T&> F>
[[nodiscard]] constexpr auto find_cycle(
    const T& initial,
    F        next
) -> Cycle {
    auto power  = usize{1};
    auto length = usize{1};
    auto slow   = initial;
    auto fast   = std::invoke(next, initial);
    while (slow != fast) {
        if (power == length) {
            slow    = fast;
            power  *= 2;
            length  = 0;
        }
        fast = std::invoke(next, fast);
        ++length;
    }

    slow = initial;
    fast = initial;
    for (usize step = 0; step < length; ++step) { fast = std::invoke(next, fast); }
    auto start = usize{0};
    while (slow != fast) {
        slow = std::invoke(next, slow);
        fast = std::invoke(next, fast);
        ++start;
    }
    return {.start = start, .length = length};
}

} // namespace aoc
