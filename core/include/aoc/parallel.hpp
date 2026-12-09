#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <atomic>
#include <concepts>
#include <functional>
#include <limits>
#include <thread>
#include <type_traits>
#include <vector>

namespace aoc {

// Lowest number from `from` satisfying `predicate`, searched by every hardware thread at
// runtime. `predicate` must be thread-safe.
template <std::predicate<i64> F>
[[nodiscard]] constexpr auto find_first_parallel(
    i64      from,
    const F& predicate
) -> i64 {
    // `if consteval` is a cppcheck syntax error
    if (std::is_constant_evaluated()) { // NOLINT(modernize-use-if-consteval)
        while (not std::invoke(predicate, from)) { ++from; }
        return from;
    } else {
        constexpr i64 chunk   = 16384;
        const auto    threads = static_cast<i64>(std::max(1U, std::thread::hardware_concurrency()));
        constexpr i64 none    = std::numeric_limits<i64>::max();
        auto          found   = std::atomic<i64>{none};
        while (found == none) {
            {
                auto workers = std::vector<std::jthread>{};
                for (i64 thread = 0; thread < threads; ++thread) {
                    workers.emplace_back([&, start = from + (thread * chunk)] {
                        for (i64 number = start; number < start + chunk; ++number) {
                            if (std::invoke(predicate, number)) {
                                auto current = found.load();
                                while (number < current
                                       and not found.compare_exchange_weak(current, number)) {}
                                return;
                            }
                        }
                    });
                }
            }
            from += threads * chunk;
        }
        return found;
    }
}

} // namespace aoc
