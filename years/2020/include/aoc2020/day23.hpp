#pragma once
#include <aoc/core.hpp>
#include <aoc2020/inputs/day23.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2020::day23 {

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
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
        next.at(order.at(i)) = order.at((i + 1) % order.size());
    });
    auto current = order.front();
    std::ranges::for_each(std::views::iota(u32{0}, moves), [&](u32) {
        const auto first       = next.at(current);
        const auto second      = next.at(first);
        const auto third       = next.at(second);
        // Skips at most the 3 picked cups; inlined arithmetic for Debug speed
        auto       destination = current == 1 ? count : current - 1;
        destination          = destination == first or destination == second or destination == third
                                 ? (destination == 1 ? count : destination - 1)
                                 : destination;
        destination          = destination == first or destination == second or destination == third
                                 ? (destination == 1 ? count : destination - 1)
                                 : destination;
        destination          = destination == first or destination == second or destination == third
                                 ? (destination == 1 ? count : destination - 1)
                                 : destination;
        next.at(current)     = next.at(third);
        next.at(third)       = next.at(destination);
        next.at(destination) = first;
        current              = next.at(current);
    });
    return next;
}
// NOLINTEND(bugprone-easily-swappable-parameters)

// Labels after cup 1
[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const u32              moves = 100
) -> std::string {
    const auto next = play(input, static_cast<u32>(strip(input).size()), moves);
    auto       cup  = u32{1};
    return std::views::iota(usize{2}, next.size())
         | std::views::transform([&](usize) {
               cup = next.at(cup);
               return static_cast<char>('0' + cup);
           })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto next = play(input, 1'000'000, 10'000'000);
    return Result{next.at(1)} * Result{next.at(next.at(1))};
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
