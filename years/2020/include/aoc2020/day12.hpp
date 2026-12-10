#pragma once
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day12.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>

namespace aoc::y2020::day12 {

using Vector = Point<Result>;

struct Ship {
    Vector position;
    Vector heading; // direction (part 1) or waypoint (part 2)
};

[[nodiscard]] constexpr auto scaled(
    const Vector vector,
    const Result factor
) noexcept -> Vector {
    return {.x = vector.x * factor, .y = vector.y * factor};
}

// Counterclockwise by `degrees`, north being +y
[[nodiscard]] constexpr auto rotated(
    const Vector vector,
    const Result degrees
) -> Vector {
    return std::ranges::fold_left(
        std::views::iota(Result{0}, (((degrees / 90) % 4) + 4) % 4),
        vector,
        [](const Vector v, Result) { return quarter_turn(v); }
    );
}

[[nodiscard]] constexpr auto direction_of(const char action) noexcept -> Vector {
    switch (action) {
    case 'N': return {.x = 0, .y = 1};
    case 'S': return {.x = 0, .y = -1};
    case 'E': return {.x = 1, .y = 0};
    default:  return {.x = -1, .y = 0};
    }
}

// Manhattan distance travelled; N/S/E/W move the ship or else the waypoint
[[nodiscard]] constexpr auto navigate(
    const std::string_view input,
    const Vector           heading,
    const bool             move_waypoint
) -> Result {
    const auto end = std::ranges::fold_left(
        lines(input),
        Ship{.position = {.x = 0, .y = 0}, .heading = heading},
        [&](Ship ship, const std::string_view line) {
            const auto action = line.front();
            const auto value  = parse_integer<Result>(line.substr(1));
            if (action == 'L') {
                ship.heading = rotated(ship.heading, value);
            } else if (action == 'R') {
                ship.heading = rotated(ship.heading, -value);
            } else if (action == 'F') {
                ship.position = ship.position + scaled(ship.heading, value);
            } else if (move_waypoint) {
                ship.heading = ship.heading + scaled(direction_of(action), value);
            } else {
                ship.position = ship.position + scaled(direction_of(action), value);
            }
            return ship;
        }
    );
    return std::max(end.position.x, -end.position.x) + std::max(end.position.y, -end.position.y);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return navigate(input, {.x = 1, .y = 0}, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return navigate(input, {.x = 10, .y = 1}, true);
}

namespace tests {
inline constexpr auto input              = R"(F10
N3
F7
R90
F11
)";
inline constexpr auto expected_result_p1 = Result{25};
inline constexpr auto expected_result_p2 = Result{286};

inline constexpr auto puzzle_expected_p1 = Result{1533};
inline constexpr auto puzzle_expected_p2 = Result{25235};
} // namespace tests

} // namespace aoc::y2020::day12
