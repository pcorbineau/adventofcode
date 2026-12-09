#pragma once
#include <aoc/boxes.hpp>
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2021/inputs/day22.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day22 {

using Cuboid = Box<3>;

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
                       const auto values = integers<Result>(line);
                       return Cuboid{
                           .low  = {values.at(0), values.at(2), values.at(4)},
                           .high = {values.at(1), values.at(3), values.at(5)},
                       };
                   })
                 | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto count_on(const Steps& steps) -> Result {
    auto reactor = DisjointBoxes<3>{};
    std::ranges::for_each(std::views::zip(steps.cuboids, steps.on), [&](const auto step) {
        const auto [cuboid, on] = step;
        if (not cuboid.empty()) { reactor.assign(cuboid, on); }
    });
    return reactor.volume();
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
