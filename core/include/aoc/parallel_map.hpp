#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <functional>
#include <thread>
#include <type_traits>
#include <vector>

namespace aoc {

// {fn(0), ..., fn(count - 1)}, computed on every hardware thread at runtime
template <typename F>
[[nodiscard]] constexpr auto parallel_map(
    const usize count,
    const F&    fn
)
    -> std::vector<std::invoke_result_t<
        const F&,
        usize>> {
    auto results = std::vector<std::invoke_result_t<const F&, usize>>(count);
    // cppcheck cannot parse `if consteval`
    if (std::is_constant_evaluated()) { // NOLINT(modernize-use-if-consteval)
        for (usize i = 0; i < count; ++i) { results.at(i) = std::invoke(fn, i); }
    } else {
        const auto workers = std::max(usize{1}, usize{std::thread::hardware_concurrency()});
        auto       threads = std::vector<std::jthread>{};
        threads.reserve(workers);
        for (usize worker = 0; worker < workers; ++worker) {
            threads.emplace_back([&results, &fn, worker, workers, count] {
                for (usize i = worker; i < count; i += workers) {
                    results.at(i) = std::invoke(fn, i);
                }
            });
        }
    }
    return results;
}

} // namespace aoc
