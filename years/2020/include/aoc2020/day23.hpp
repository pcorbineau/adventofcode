#pragma once
#include <aoc/core.hpp>
#include <aoc2020/inputs/day23.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2020::day23 {

// next[cup] is the cup clockwise of `cup` (cups are labelled 1..count)
[[nodiscard]] constexpr auto play(
    const std::string_view input,
    const u32              count,
    const u32              moves
) -> std::vector<u32> {
    auto order = strip(input)
               | std::views::transform([](const char c) { return static_cast<u32>(c - '0'); })
               | std::ranges::to<std::vector>();
    order.append_range(std::views::iota(static_cast<u32>(order.size()) + 1, count + 1));
    auto next = std::vector<u32>(count + 1, 0);
    std::ranges::for_each(std::views::iota(usize{0}, order.size()), [&](const usize i) {
        next[order[i]] = order[(i + 1) % order.size()];
    });
    auto current = order.front();
    std::ranges::for_each(std::views::iota(u32{0}, moves), [&](u32) {
        const auto first  = next[current];
        const auto second = next[first];
        const auto third  = next[second];
        const auto below  = [&](const u32 cup) { return cup == 1 ? count : cup - 1; };
        const auto skip   = [&](const u32 cup) {
            return cup == first or cup == second or cup == third ? below(cup) : cup;
        };
        // At most 3 picked cups to skip
        const auto destination = skip(skip(skip(below(current))));
        next[current]          = next[third];
        next[third]            = next[destination];
        next[destination]      = first;
        current                = next[current];
    });
    return next;
}

// Labels after cup 1
[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const u32              moves = 100
) -> std::string {
    const auto next = play(input, static_cast<u32>(strip(input).size()), moves);
    auto       cup  = u32{1};
    return std::views::iota(usize{2}, next.size())
         | std::views::transform([&](usize) {
               cup = next[cup];
               return static_cast<char>('0' + cup);
           })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto next = play(input, 1'000'000, 10'000'000);
    return Result{next[1]} * Result{next[next[1]]};
}

namespace tests {
inline constexpr auto input                  = "389125467\n";
inline constexpr auto moves                  = u32{10};
inline constexpr auto expected_result_p1     = std::string_view{"92658374"};
inline constexpr auto expected_result_p1_100 = std::string_view{"67384529"};
inline constexpr auto expected_result_p2     = Result{149245887792};

inline constexpr auto puzzle_expected_p1 = std::string_view{"43896725"};
inline constexpr auto puzzle_expected_p2 = Result{2911418906};
} // namespace tests

} // namespace aoc::y2020::day23
