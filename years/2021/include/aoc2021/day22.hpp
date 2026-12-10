#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2021/inputs/day22.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day22 {

inline constexpr auto axes = std::views::iota(usize{0}, usize{3});

// Cubes x, y, z in [low, high], bounds inclusive; empty when some low > high
struct Cuboid {
    std::array<Result, 3> low;
    std::array<Result, 3> high;

    [[nodiscard]] constexpr auto empty() const -> bool {
        return std::ranges::any_of(axes, [&](const usize axis) {
            return low.at(axis) > high.at(axis);
        });
    }

    [[nodiscard]] constexpr auto volume() const -> Result {
        return product(axes | std::views::transform([&](const usize axis) {
                           return high.at(axis) - low.at(axis) + 1;
                       }));
    }

    [[nodiscard]] constexpr auto intersect(const Cuboid& other) const -> Cuboid {
        auto result = Cuboid{};
        std::ranges::for_each(axes, [&](const usize axis) {
            result.low.at(axis)  = std::max(low.at(axis), other.low.at(axis));
            result.high.at(axis) = std::min(high.at(axis), other.high.at(axis));
        });
        return result;
    }
};

// Pieces of `cuboid` outside `cut`, sliced off one axis at a time
[[nodiscard]] constexpr auto subtract(
    const Cuboid& cuboid,
    const Cuboid& cut
) -> std::vector<Cuboid> {
    if (cuboid.intersect(cut).empty()) { return {cuboid}; }
    auto rest   = cuboid;
    auto pieces = std::vector<Cuboid>{};
    std::ranges::for_each(axes, [&](const usize axis) {
        if (rest.low.at(axis) < cut.low.at(axis)) {
            auto piece          = rest;
            piece.high.at(axis) = cut.low.at(axis) - 1;
            rest.low.at(axis)   = cut.low.at(axis);
            pieces.push_back(piece);
        }
        if (rest.high.at(axis) > cut.high.at(axis)) {
            auto piece         = rest;
            piece.low.at(axis) = cut.high.at(axis) + 1;
            rest.high.at(axis) = cut.high.at(axis);
            pieces.push_back(piece);
        }
    });
    return pieces;
}

struct Steps {
    std::vector<bool>   on;
    std::vector<Cuboid> cuboids;
};

[[nodiscard]] constexpr auto parse_steps(const std::string_view input) -> Steps {
    const auto rows = lines(input) | std::ranges::to<std::vector>();
    return {
        .on
        = rows
        | std::views::transform([](const std::string_view line) { return line.starts_with("on"); })
        | std::ranges::to<std::vector>(),
        .cuboids = rows
                 | std::views::transform([](const std::string_view line) {
                       // "on x=10..12,y=10..12,z=10..12"
                       const auto values = integers<Result>(line);
                       return Cuboid{
                           .low  = {values.at(0), values.at(2), values.at(4)},
                           .high = {values.at(1), values.at(3), values.at(5)},
                       };
                   })
                 | std::ranges::to<std::vector>(),
    };
}

// The lit cubes are kept as disjoint cuboids
[[nodiscard]] constexpr auto count_on(const Steps& steps) -> Result {
    const auto lit = std::ranges::fold_left(
        std::views::zip(steps.cuboids, steps.on),
        std::vector<Cuboid>{},
        [](const std::vector<Cuboid>& cuboids, const auto step) {
            const auto [cut, on] = step;
            if (cut.empty()) { return cuboids; }
            auto next
                = cuboids
                | std::views::transform([&](const Cuboid& cuboid) { return subtract(cuboid, cut); })
                | std::views::join
                | std::ranges::to<std::vector>();
            if (on) { next.push_back(cut); }
            return next;
        }
    );
    return sum(lit | std::views::transform(&Cuboid::volume));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    constexpr auto region = Cuboid{.low = {-50, -50, -50}, .high = {50, 50, 50}};
    auto           steps  = parse_steps(input);
    std::ranges::for_each(steps.cuboids, [&](Cuboid& cuboid) {
        cuboid = cuboid.intersect(region);
    });
    return count_on(steps);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_on(parse_steps(input));
}

namespace tests {
inline constexpr auto input              = R"(on x=10..12,y=10..12,z=10..12
on x=11..13,y=11..13,z=11..13
off x=9..11,y=9..11,z=9..11
on x=10..10,y=10..10,z=10..10
)";
inline constexpr auto expected_result_p1 = Result{39};
inline constexpr auto expected_result_p2 = Result{39};

inline constexpr auto puzzle_expected_p1 = Result{576028};
inline constexpr auto puzzle_expected_p2 = Result{1387966280636636};
} // namespace tests

} // namespace aoc::y2021::day22
