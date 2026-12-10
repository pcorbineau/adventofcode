#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2019/inputs/day12.hpp>

#include <array>
#include <functional>
#include <numeric>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2019::day12 {

inline constexpr auto moons = usize{4};

// Positions and velocities of the moons along one axis
struct Axis {
    std::array<Result, moons> positions;
    std::array<Result, moons> velocities;

    constexpr auto operator==(const Axis&) const -> bool = default;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::array<
    Axis,
    3> {
    const auto coordinates = lines(input)
                           | std::views::transform([](const std::string_view line) {
                                 return split(line, '=')
                                      | std::views::drop(1)
                                      | to_integer<Result>
                                      | std::ranges::to<std::vector>();
                             })
                           | std::ranges::to<std::vector>();
    auto axes = std::array<Axis, 3>{};
    std::ranges::for_each(std::views::iota(usize{0}, axes.size()), [&](const usize axis) {
        std::ranges::copy(
            coordinates | std::views::transform([&](const auto& moon) { return moon.at(axis); }),
            axes.at(axis).positions.begin()
        );
    });
    return axes;
}

[[nodiscard]] constexpr auto sign(const Result value) noexcept -> Result {
    return static_cast<Result>(value > 0) - static_cast<Result>(value < 0);
}

// Unrolled at compile time: this runs hundreds of thousands of times
constexpr auto step(Axis& axis) noexcept -> void {
    [&]<usize... Moon>(std::index_sequence<Moon...>) {
        const auto pull = [&]<usize Target>(std::integral_constant<usize, Target>) {
            return (sign(std::get<Moon>(axis.positions) - std::get<Target>(axis.positions)) + ...);
        };
        ((std::get<Moon>(axis.velocities) += pull(std::integral_constant<usize, Moon>{})), ...);
        ((std::get<Moon>(axis.positions) += std::get<Moon>(axis.velocities)), ...);
    }(std::make_index_sequence<moons>{});
}

// Total energy after `steps` steps
[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const Result           steps = 1000
) -> Result {
    auto axes = parse_input(input);
    std::ranges::for_each(axes, [&](Axis& axis) {
        std::ranges::for_each(std::views::iota(Result{0}, steps), [&](const Result) {
            step(axis);
        });
    });
    const auto energy = [&](const usize moon, const auto& values) {
        return sum(axes | std::views::transform([&](const Axis& axis) {
                       const auto value = std::invoke(values, axis).at(moon);
                       return value < 0 ? -value : value;
                   }));
    };
    return sum(std::views::iota(usize{0}, moons) | std::views::transform([&](const usize moon) {
                   return energy(moon, &Axis::positions) * energy(moon, &Axis::velocities);
               }));
}

// The motion is reversible: each axis cycles back to its initial state
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::fold_left(
        parse_input(input) | std::views::transform([](const Axis& initial) {
            auto axis   = initial;
            auto period = Result{0};
            repeat_until([&] {
                step(axis);
                ++period;
                return axis == initial;
            });
            return period;
        }),
        Result{1},
        [](const Result lhs, const Result rhs) { return std::lcm(lhs, rhs); }
    );
}

namespace tests {
inline constexpr auto input              = R"(<x=-1, y=0, z=2>
<x=2, y=-10, z=-7>
<x=4, y=-8, z=8>
<x=3, y=5, z=-1>
)";
inline constexpr auto steps              = Result{10};
inline constexpr auto expected_result_p1 = Result{179};
inline constexpr auto expected_result_p2 = Result{2772};

inline constexpr auto puzzle_expected_p1 = Result{8362};
inline constexpr auto puzzle_expected_p2 = Result{478373365921244};
} // namespace tests

} // namespace aoc::y2019::day12
