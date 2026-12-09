#pragma once
#include <aoc/core.hpp>
#include <aoc/grid.hpp>
#include <aoc2024/inputs/day06.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day06 {

inline constexpr auto obstacle = '#';
inline constexpr auto exited   = isize{-1};

// Up, right, down, left: turning right is the next one
inline constexpr auto directions = std::to_array<Point<isize>>({
    {.x = 0, .y = -1},
    {.x = 1, .y = 0},
    {.x = 0, .y = 1},
    {.x = -1, .y = 0},
});

struct Lab {
    Grid                              grid;
    isize                             start;
    // [direction][cell]: cell where the guard stops before an obstacle, or `exited`
    std::array<std::vector<isize>, 4> stops;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Lab {
    auto        lab  = Lab{.grid = parse_grid(input), .start = 0, .stops = {}};
    const auto& grid = lab.grid;
    lab.start        = static_cast<isize>(grid.cells.find('^'));
    const auto size  = grid.width * grid.height;
    std::ranges::for_each(std::views::iota(usize{0}, directions.size()), [&](const usize dir) {
        auto& stops = lab.stops.at(dir);
        stops.resize(static_cast<usize>(size));
        const auto step = directions.at(dir);
        const auto fill = [&](const isize index) {
            const auto next = grid.point_of(index) + step;
            if (not grid.contains(next)) {
                stops.at(static_cast<usize>(index)) = exited;
            } else if (grid.at(next) == obstacle) {
                stops.at(static_cast<usize>(index)) = index;
            } else {
                stops.at(static_cast<usize>(index))
                    = stops.at(static_cast<usize>((next.y * grid.width) + next.x));
            }
        };
        // Up and left read smaller indices, down and right greater ones
        if (step.x + step.y < 0) {
            std::ranges::for_each(std::views::iota(isize{0}, size), fill);
        } else {
            std::ranges::for_each(std::views::iota(isize{0}, size) | std::views::reverse, fill);
        }
    });
    return lab;
}

// Distinct cells visited by the guard
[[nodiscard]] constexpr auto patrol(const Lab& lab) -> std::vector<isize> {
    const auto& grid    = lab.grid;
    auto        seen    = std::vector<bool>(grid.cells.size());
    auto        visited = std::vector<isize>{};
    auto        point   = grid.point_of(lab.start);
    auto        dir     = usize{0};
    repeat_until([&] {
        const auto index = (point.y * grid.width) + point.x;
        if (not seen.at(static_cast<usize>(index))) {
            seen.at(static_cast<usize>(index)) = true;
            visited.push_back(index);
        }
        const auto next = point + directions.at(dir);
        if (not grid.contains(next)) { return true; }
        if (grid.at(next) == obstacle) {
            dir = (dir + 1) % directions.size();
        } else {
            point = next;
        }
        return false;
    });
    return visited;
}

// Jumps from stop to stop, with an extra obstacle at `blocked`
[[nodiscard]] constexpr auto loops(
    const Lab&          lab,
    const isize         blocked,
    std::vector<usize>& marks,
    const usize         mark
) -> bool {
    const auto& grid   = lab.grid;
    const auto  target = grid.point_of(blocked);
    auto        index  = lab.start;
    auto        dir    = usize{0};
    auto        looped = false;
    repeat_until([&] {
        const auto point    = grid.point_of(index);
        const auto step     = directions.at(dir);
        const auto stop     = lab.stops.at(dir).at(static_cast<usize>(index));
        // Distance to the extra obstacle when it is ahead on this line
        const auto delta    = target - point;
        const auto distance = (delta.x * step.x) + (delta.y * step.y);
        const auto ahead
            = distance > 0 and delta.x == step.x * distance and delta.y == step.y * distance;
        const auto stop_distance = [&] {
            if (stop == exited) { return grid.width + grid.height; }
            const auto end = grid.point_of(stop) - point;
            return (end.x * step.x) + (end.y * step.y);
        }();
        if (ahead and distance <= stop_distance) {
            const auto before = target - step;
            index             = (before.y * grid.width) + before.x;
        } else if (stop == exited) {
            return true;
        } else {
            index = stop;
        }
        dir        = (dir + 1) % directions.size();
        auto& seen = marks.at((static_cast<usize>(index) * directions.size()) + dir);
        if (seen == mark) {
            looped = true;
            return true;
        }
        seen = mark;
        return false;
    });
    return looped;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ssize(patrol(parse_input(input)));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto lab   = parse_input(input);
    auto       marks = std::vector<usize>(lab.grid.cells.size() * directions.size());
    const auto path  = patrol(lab);
    // Visit i > 0 is marked with i
    return static_cast<Result>(
        std::ranges::count_if(std::views::iota(usize{1}, path.size()), [&](const usize visit) {
            return loops(lab, path.at(visit), marks, visit);
        })
    );
}

namespace tests {
inline constexpr auto input              = R"(....#.....
.........#
..........
..#.......
.......#..
..........
.#..^.....
........#.
#.........
......#...
)";
inline constexpr auto expected_result_p1 = Result{41};
inline constexpr auto expected_result_p2 = Result{6};

inline constexpr auto puzzle_expected_p1 = Result{5305};
inline constexpr auto puzzle_expected_p2 = Result{2143};
} // namespace tests

} // namespace aoc::y2024::day06
