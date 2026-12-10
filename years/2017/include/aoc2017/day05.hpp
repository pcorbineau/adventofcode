#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day05.hpp>

#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day05 {

// Steps to jump out of the list, `change(offset)` updating each offset left
[[nodiscard]] constexpr auto steps_to_exit(
    const std::string_view input,
    auto                   change
) -> Result {
    auto       offsets = lines(input) | to_integer<isize> | std::ranges::to<std::vector>();
    const auto size    = std::ssize(offsets);
    auto       index   = isize{0};
    auto       steps   = Result{0};
    repeat_until([&] {
        auto& offset  = offsets.at(static_cast<usize>(index));
        index        += offset;
        offset       += change(offset);
        ++steps;
        return index < 0 or index >= size;
    });
    return steps;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return steps_to_exit(input, [](const isize /*offset*/) { return isize{1}; });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return steps_to_exit(input, [](const isize offset) { return offset >= 3 ? -1 : 1; });
}

namespace tests {
inline constexpr auto input              = "0\n3\n0\n1\n-3\n";
inline constexpr auto expected_result_p1 = Result{5};
inline constexpr auto expected_result_p2 = Result{10};

inline constexpr auto puzzle_expected_p1 = Result{360603};
inline constexpr auto puzzle_expected_p2 = Result{25347697};
} // namespace tests

} // namespace aoc::y2017::day05
