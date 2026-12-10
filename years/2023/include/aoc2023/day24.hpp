#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day24.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2023::day24 {

struct Hailstone {
    std::array<Result, 3> position;
    std::array<Result, 3> velocity;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Hailstone> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto values = line
                                 | std::views::transform([](const char c) {
                                       return c == ',' or c == '@' ? ' ' : c;
                                   })
                                 | std::ranges::to<std::string>();
               const auto numbers
                   = split(values, ' ') | to_integer<Result> | std::ranges::to<std::vector>();
               auto stone = Hailstone{};
               std::ranges::copy(numbers | std::views::take(3), stone.position.begin());
               std::ranges::copy(numbers | std::views::drop(3), stone.velocity.begin());
               return stone;
           })
         | std::ranges::to<std::vector>();
}

// Hailstones whose future xy paths cross inside [low, high]^2
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto crossings(
    const std::string_view input,
    const Result           low,
    const Result           high
) -> Result {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    const auto stones = parse_input(input);
    const auto cross  = [&](const Hailstone& a, const Hailstone& b) {
        auto det = (a.velocity.at(0) * b.velocity.at(1)) - (a.velocity.at(1) * b.velocity.at(0));
        if (det == 0) { return false; }
        const auto dx = b.position.at(0) - a.position.at(0);
        const auto dy = b.position.at(1) - a.position.at(1);
        auto       t  = (dx * b.velocity.at(1)) - (dy * b.velocity.at(0));
        auto       s  = (dx * a.velocity.at(1)) - (dy * a.velocity.at(0));
        if (det < 0) {
            det = -det;
            t   = -t;
            s   = -s;
        }
        if (t < 0 or s < 0) { return false; }
        const auto time = static_cast<f64>(t) / static_cast<f64>(det);
        const auto x
            = static_cast<f64>(a.position.at(0)) + (static_cast<f64>(a.velocity.at(0)) * time);
        const auto y
            = static_cast<f64>(a.position.at(1)) + (static_cast<f64>(a.velocity.at(1)) * time);
        const auto lo = static_cast<f64>(low);
        const auto hi = static_cast<f64>(high);
        return x >= lo and x <= hi and y >= lo and y <= hi;
    };
    return sum(
        std::views::iota(usize{0}, stones.size()) | std::views::transform([&](const usize i) {
            return static_cast<Result>(
                std::ranges::count_if(std::views::iota(i + 1, stones.size()), [&](const usize j) {
                    return cross(stones.at(i), stones.at(j));
                })
            );
        })
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return crossings(input, 200'000'000'000'000, 400'000'000'000'000);
}

inline constexpr auto max_speed = Result{1000};

// Candidate rock speeds on `axis`: two hailstones with the same speed v stay
// at a constant distance d, which the rock covers in whole steps of (speed - v)
[[nodiscard]] constexpr auto speed_candidates(
    const std::vector<Hailstone>& stones,
    const usize                   axis
) -> std::vector<Result> {
    const auto pairs = std::views::cartesian_product(stones, stones)
                     | std::views::filter([&](const auto& pair) {
                           const auto& [a, b] = pair;
                           return &a < &b and a.velocity.at(axis) == b.velocity.at(axis);
                       })
                     | std::ranges::to<std::vector>();
    return std::views::iota(-max_speed, max_speed + 1)
         | std::views::filter([&](const Result speed) {
               return std::ranges::all_of(pairs, [&](const auto& pair) {
                   const auto& [a, b]  = pair;
                   const auto relative = speed - a.velocity.at(axis);
                   return relative != 0
                      and (b.position.at(axis) - a.position.at(axis)) % relative == 0;
               });
           })
         | std::ranges::to<std::vector>();
}

// Sum of the rock coordinates when thrown at speed (vx, vy), if consistent
[[nodiscard]] constexpr auto throw_with(
    const std::vector<Hailstone>& stones,
    const Result                  vx,
    const Result                  vy
) -> std::optional<Result> {
    const auto& a   = stones.at(0);
    const auto& b   = stones.at(1);
    const auto  ax  = a.velocity.at(0) - vx;
    const auto  ay  = a.velocity.at(1) - vy;
    const auto  bx  = b.velocity.at(0) - vx;
    const auto  by  = b.velocity.at(1) - vy;
    const auto  det = (ax * by) - (ay * bx);
    if (det == 0) { return std::nullopt; }
    const auto dx = b.position.at(0) - a.position.at(0);
    const auto dy = b.position.at(1) - a.position.at(1);
    const auto ta = (dx * by) - (dy * bx);
    const auto tb = (dx * ay) - (dy * ax);
    if (ta % det != 0 or tb % det != 0 or ta / det == tb / det) { return std::nullopt; }
    const auto t        = ta / det;
    const auto u        = tb / det;
    const auto x        = a.position.at(0) + (ax * t);
    const auto y        = a.position.at(1) + (ay * t);
    const auto hits_all = std::ranges::all_of(stones, [&](const Hailstone& stone) {
        const auto sx = stone.velocity.at(0) - vx;
        const auto sy = stone.velocity.at(1) - vy;
        return ((x - stone.position.at(0)) * sy) == ((y - stone.position.at(1)) * sx);
    });
    if (not hits_all) { return std::nullopt; }
    const auto za = a.position.at(2) + (a.velocity.at(2) * t);
    const auto zb = b.position.at(2) + (b.velocity.at(2) * u);
    const auto vz = (za - zb) / (t - u);
    return x + y + za - (vz * t);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto stones = parse_input(input);
    auto       speeds
        = std::views::cartesian_product(speed_candidates(stones, 0), speed_candidates(stones, 1))
        | std::views::transform([&](const auto& speed) {
              return throw_with(stones, std::get<0>(speed), std::get<1>(speed));
          })
        | std::views::filter([](const auto& rock) { return rock.has_value(); });
    return (*std::ranges::begin(speeds)).value_or(0);
}

namespace tests {
inline constexpr auto input              = R"(19, 13, 30 @ -2,  1, -2
18, 19, 22 @ -1, -1, -2
20, 25, 34 @ -2, -2, -4
12, 31, 28 @ -1, -2, -1
20, 19, 15 @  1, -5, -3
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{47};

inline constexpr auto puzzle_expected_p1 = Result{27732};
inline constexpr auto puzzle_expected_p2 = Result{641619849766168};
} // namespace tests

} // namespace aoc::y2023::day24
