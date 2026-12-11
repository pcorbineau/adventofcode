#pragma once
#include <aoc/text.hpp>
#include <aoc2021/inputs/day17.hpp>

#include <algorithm>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day17 {

struct Target {
    Result x_min;
    Result x_max;
    Result y_min;
    Result y_max;
};

[[nodiscard]] constexpr auto parse_target(const std::string_view input) -> Target {
    // "target area: x=20..30, y=-10..-5"
    const auto values = integers<Result>(input);
    return {
        .x_min = values.at(0),
        .x_max = values.at(1),
        .y_min = values.at(2),
        .y_max = values.at(3),
    };
}

struct Span {
    Result low;
    Result high;
};

struct Steps {
    Result first;
    Result last;
};

// Position after `step` steps along an axis starting at `velocity`, the speed dropping by 1 each
// step
[[nodiscard]] constexpr auto travelled(
    const Result velocity,
    const Result step
) noexcept -> Result {
    return (velocity * step) - (step * (step - 1) / 2);
}

// Steps 1..max_step whose position lies in `span`; contiguous as the trajectory is monotonic
// there
template <typename Position>
[[nodiscard]] constexpr auto steps_inside(
    const Position& position,
    const Span      span,
    const Result    max_step
) -> std::optional<Steps> {
    auto inside
        = std::views::iota(Result{1}, max_step + 1) | std::views::filter([&](const Result step) {
              const auto value = position(step);
              return span.low <= value and value <= span.high;
          });
    if (inside.empty()) { return std::nullopt; }
    return Steps{.first = *std::ranges::begin(inside), .last = std::ranges::max(inside)};
}

// Assumes the target is below the start: shooting up at v comes back down at -(v + 1)
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto target   = parse_target(input);
    const auto velocity = -target.y_min - 1;
    return velocity * (velocity + 1) / 2;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto target   = parse_target(input);
    const auto max_step = (2 * -target.y_min) + 2;
    const auto x_steps
        = std::views::iota(Result{1}, target.x_max + 1)
        | std::views::transform([&](const Result velocity) {
              return steps_inside(
                  [&](const Result step) { return travelled(velocity, std::min(step, velocity)); },
                  Span{.low = target.x_min, .high = target.x_max},
                  max_step
              );
          })
        | std::views::filter([](const auto& steps) { return steps.has_value(); })
        | std::ranges::to<std::vector>();
    const auto y_steps = std::views::iota(target.y_min, -target.y_min)
                       | std::views::transform([&](const Result velocity) {
                             return steps_inside(
                                 [&](const Result step) { return travelled(velocity, step); },
                                 Span{.low = target.y_min, .high = target.y_max},
                                 max_step
                             );
                         })
                       | std::views::filter([](const auto& steps) { return steps.has_value(); })
                       | std::ranges::to<std::vector>();
    return static_cast<Result>(
        std::ranges::count_if(std::views::cartesian_product(x_steps, y_steps), [](const auto pair) {
            const auto& [x, y] = pair;
            return x->first <= y->last and y->first <= x->last;
        })
    );
}

namespace tests {
inline constexpr auto input              = "target area: x=20..30, y=-10..-5\n";
inline constexpr auto expected_result_p1 = Result{45};
inline constexpr auto expected_result_p2 = Result{112};

inline constexpr auto puzzle_expected_p1 = Result{4950};
inline constexpr auto puzzle_expected_p2 = Result{1477};
} // namespace tests

} // namespace aoc::y2021::day17
