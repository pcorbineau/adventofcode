#pragma once
#include <aoc/core.hpp>
#include <aoc/cycle.hpp>
#include <aoc/integers.hpp>
#include <aoc2017/inputs/day06.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day06 {

using Banks = std::vector<Result>;

// Spreads the blocks of the fullest bank over the following ones
[[nodiscard]] constexpr auto reallocate(const Banks& banks) -> Banks {
    const auto size    = std::ssize(banks);
    const auto fullest = std::ranges::distance(banks.begin(), std::ranges::max_element(banks));
    const auto blocks  = banks.at(static_cast<usize>(fullest));
    return std::views::iota(isize{0}, size)
         | std::views::transform([&](const isize index) {
               const auto distance = (index - fullest - 1 + size) % size;
               return (index == fullest ? 0 : banks.at(static_cast<usize>(index)))
                    + (blocks / size)
                    + Result{distance < blocks % size};
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto cycle_of(const std::string_view input) -> Cycle {
    return find_cycle(integers<Result>(input), reallocate);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto cycle = cycle_of(input);
    return static_cast<Result>(cycle.start + cycle.length);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return static_cast<Result>(cycle_of(input).length);
}

namespace tests {
inline constexpr auto input              = "0 2 7 0\n";
inline constexpr auto expected_result_p1 = Result{5};
inline constexpr auto expected_result_p2 = Result{4};

inline constexpr auto puzzle_expected_p1 = Result{4074};
inline constexpr auto puzzle_expected_p2 = Result{2793};
} // namespace tests

} // namespace aoc::y2017::day06
