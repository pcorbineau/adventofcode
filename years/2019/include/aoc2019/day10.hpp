#pragma once
#include <aoc/grid.hpp>
#include <aoc/point.hpp>
#include <aoc/types.hpp>
#include <aoc2019/inputs/day10.hpp>

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2019::day10 {

using Vector = Point<isize>;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Vector> {
    const auto grid = parse_grid(input);
    return grid.points()
         | std::views::filter([&](const Vector point) { return grid.at(point) == '#'; })
         | std::ranges::to<std::vector>();
}

// Steps of the smallest integer vector along `delta`
[[nodiscard]] constexpr auto steps(const Vector delta) -> isize {
    return std::gcd(delta.x, delta.y);
}

[[nodiscard]] constexpr auto direction(const Vector delta) -> Vector {
    const auto divisor = steps(delta);
    return {.x = delta.x / divisor, .y = delta.y / divisor};
}

// Clockwise order starting up, y growing downwards
[[nodiscard]] constexpr auto clockwise_less(
    const Vector lhs,
    const Vector rhs
) noexcept -> bool {
    const auto half = [](const Vector vector) {
        return vector.x > 0 or (vector.x == 0 and vector.y < 0) ? 0 : 1;
    };
    if (half(lhs) != half(rhs)) { return half(lhs) < half(rhs); }
    return (lhs.x * rhs.y) - (lhs.y * rhs.x) > 0;
}

// Directions are stored in a side x side table: maps are smaller than side / 2
inline constexpr auto side = isize{128};

// Number of distinct directions from `station`
[[nodiscard]] constexpr auto visible(
    const std::vector<Vector>& asteroids,
    const Vector               station,
    std::vector<bool>&         seen // indexed by direction, all false
) -> Result {
    const auto indices
        = asteroids
        | std::views::filter([&](const Vector asteroid) { return asteroid != station; })
        | std::views::transform([&](const Vector asteroid) {
              const auto unit = direction(asteroid - station);
              return static_cast<usize>(((unit.y + (side / 2)) * side) + unit.x + (side / 2));
          })
        | std::ranges::to<std::vector>();
    const auto count = std::ranges::count_if(indices, [&](const usize index) {
        const auto first = not seen.at(index);
        seen.at(index)   = true;
        return first;
    });
    std::ranges::for_each(indices, [&](const usize index) { seen.at(index) = false; });
    return count;
}

[[nodiscard]] constexpr auto best_station(const std::vector<Vector>& asteroids) -> std::pair<
    Vector,
    Result> {
    auto       seen   = std::vector<bool>(static_cast<usize>(side * side));
    const auto counts = asteroids
                      | std::views::transform([&](const Vector station) {
                            return std::pair{station, visible(asteroids, station, seen)};
                        })
                      | std::ranges::to<std::vector>();
    return std::ranges::max(counts, {}, &std::pair<Vector, Result>::second);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return best_station(parse_input(input)).second;
}

// 100 * x + y of the 200th asteroid vaporized by the rotating laser
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    struct Target {
        Vector delta;
        isize  turn;  // laser rotations before reaching it
        usize  order; // in a single rotation
    };

    const auto asteroids = parse_input(input);
    const auto station   = best_station(asteroids).first;
    auto       targets   = asteroids
                 | std::views::filter([&](const Vector asteroid) { return asteroid != station; })
                 | std::views::transform([&](const Vector asteroid) {
                       return Target{.delta = asteroid - station, .turn = 0, .order = 0};
                   })
                 | std::ranges::to<std::vector>();
    std::ranges::sort(targets, [](const Target& lhs, const Target& rhs) {
        const auto lhs_direction = direction(lhs.delta);
        const auto rhs_direction = direction(rhs.delta);
        if (lhs_direction != rhs_direction) { return clockwise_less(lhs_direction, rhs_direction); }
        return steps(lhs.delta) < steps(rhs.delta);
    });
    std::ranges::for_each(std::views::iota(usize{1}, targets.size()), [&](const usize index) {
        const auto& previous = targets.at(index - 1);
        auto&       target   = targets.at(index);
        target.order         = index;
        if (direction(previous.delta) == direction(target.delta)) {
            target.turn = previous.turn + 1;
        }
    });
    std::ranges::sort(targets, {}, [](const Target& target) {
        return std::pair{target.turn, target.order};
    });
    const auto vaporized = station + targets.at(199).delta;
    return (100 * vaporized.x) + vaporized.y;
}

namespace tests {
inline constexpr auto small_input        = R"(.#..#
.....
#####
....#
...##
)";
inline constexpr auto small_expected_p1  = Result{8};
inline constexpr auto input              = R"(.#..##.###...#######
##.############..##.
.#.######.########.#
.###.#######.####.#.
#####.##.#.##.###.##
..#####..#.#########
####################
#.####....###.#.#.##
##.#################
#####.##.###..####..
..######..##.#######
####.##.####...##..#
.#####..#.######.###
##...#.##########...
#.##########.#######
.####.#.###.###.#.##
....##.##.###..#####
.#.#.###########.###
#.#.#.#####.####.###
###.##.####.##.#..##
)";
inline constexpr auto expected_result_p1 = Result{210};
inline constexpr auto expected_result_p2 = Result{802};

inline constexpr auto puzzle_expected_p1 = Result{347};
inline constexpr auto puzzle_expected_p2 = Result{829};
} // namespace tests

} // namespace aoc::y2019::day10
