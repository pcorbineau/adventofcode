#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/ranges.hpp>
#include <aoc2019/inputs/day17.hpp>
#include <aoc2019/intcode.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2019::day17 {

using Vector = Point<isize>;

inline constexpr auto max_length    = usize{20};
inline constexpr auto max_functions = usize{3};

[[nodiscard]] constexpr auto camera(const std::string_view input) -> std::string {
    return run_program(input, {})
         | std::views::transform([](const i64 code) { return static_cast<char>(code); })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto is_scaffold(
    const Grid&  grid,
    const Vector point
) -> bool {
    return grid.contains(point) and grid.at(point) != '.';
}

[[nodiscard]] constexpr auto alignment(const std::string_view view) -> Result {
    const auto grid       = parse_grid(view);
    const auto directions = std::to_array<Vector>(
        {{.x = 0, .y = -1}, {.x = 1, .y = 0}, {.x = 0, .y = 1}, {.x = -1, .y = 0}}
    );
    return sum(
        grid.points()
        | std::views::filter([&](const Vector point) {
              return is_scaffold(grid, point)
                 and std::ranges::all_of(directions, [&](const Vector direction) {
                         return is_scaffold(grid, point + direction);
                     });
          })
        | std::views::transform([](const Vector point) { return point.x * point.y; })
    );
}

// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto decimal(const int value) -> std::string {
    const auto digit = static_cast<char>('0' + (value % 10));
    return value < 10 ? std::string(1, digit) : decimal(value / 10) + digit;
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto facing_of(const char robot) noexcept -> Vector {
    switch (robot) {
    case '^': return {.x = 0, .y = -1};
    case 'v': return {.x = 0, .y = 1};
    case '<': return {.x = -1, .y = 0};
    default:  return {.x = 1, .y = 0};
    }
}

// Moves along the whole scaffold, e.g. "R,8"
[[nodiscard]] constexpr auto path(const std::string_view view) -> std::vector<std::string> {
    const auto grid     = parse_grid(view);
    auto       position = grid.point_of(static_cast<isize>(grid.cells.find_first_of("^v<>")));
    auto       facing   = facing_of(grid.at(position));
    auto       moves    = std::vector<std::string>{};
    repeat_until([&] {
        const auto right = quarter_turn(facing);
        const auto left  = Vector{.x = facing.y, .y = -facing.x};
        if (is_scaffold(grid, position + right)) {
            moves.emplace_back("R");
            facing = right;
        } else if (is_scaffold(grid, position + left)) {
            moves.emplace_back("L");
            facing = left;
        } else {
            return true;
        }
        auto steps = 0;
        repeat_until([&] {
            if (not is_scaffold(grid, position + facing)) { return true; }
            position = position + facing;
            ++steps;
            return false;
        });
        moves.back() += "," + decimal(steps);
        return false;
    });
    return moves;
}

[[nodiscard]] constexpr auto join(const std::vector<std::string>& parts) -> std::string {
    return parts | std::views::join_with(',') | std::ranges::to<std::string>();
}

// NOLINTBEGIN(misc-no-recursion)
// Main routine then functions A, B and C, each on its own line
[[nodiscard]] constexpr auto routine(const std::vector<std::string>& moves) -> std::string {
    using Function   = std::vector<std::string>;
    const auto solve = [&](this const auto&      self,
                           const usize           position,
                           std::vector<Function> functions,
                           std::string           main) -> std::optional<std::string> {
        if (main.size() > max_length + 1) { return std::nullopt; }
        if (position == moves.size()) {
            main.back() = '\n';
            return main
                 + (functions
                    | std::views::transform(join)
                    | std::views::join_with('\n')
                    | std::ranges::to<std::string>())
                 + '\n';
        }
        const auto matches = [&](const Function& function) {
            return function.size() <= moves.size() - position
               and std::ranges::equal(
                       moves | std::views::drop(position) | std::views::take(function.size()),
                       function
               );
        };
        const auto use = [&](const usize index, std::vector<Function> candidates) {
            const auto length = candidates.at(index).size();
            return self(
                position + length,
                std::move(candidates),
                main + static_cast<char>('A' + index) + ','
            );
        };
        auto result = std::optional<std::string>{};
        // The boolean only decides whether to stop early: `result` holds the answer
        static_cast<void>(std::ranges::any_of(
            std::views::iota(usize{0}, functions.size()),
            [&](const usize index) {
                if (matches(functions.at(index))) { result = use(index, functions); }
                return result.has_value();
            }
        ));
        if (result or functions.size() == max_functions) { return result; }
        static_cast<void>(std::ranges::any_of(
            std::views::iota(usize{1}, moves.size() - position + 1) | std::views::reverse,
            [&](const usize length) {
                auto function = moves
                              | std::views::drop(position)
                              | std::views::take(length)
                              | std::ranges::to<std::vector>();
                if (join(function).size() > max_length) { return false; }
                auto candidates = functions;
                candidates.push_back(std::move(function));
                const auto index = candidates.size() - 1;
                result           = use(index, std::move(candidates));
                return result.has_value();
            }
        ));
        return result;
    };
    return solve(0, {}, "").value_or("");
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return alignment(camera(input));
}

// Dust collected by the robot walking the whole scaffold
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto robot  = Intcode{parse_program(input)};
    robot.at(0) = 2;
    robot.push_text(routine(path(camera(input))) + "n\n");
    return robot.outputs().back();
}

namespace tests {
inline constexpr auto view               = R"(..#..........
..#..........
#######...###
#.#...#...#.#
#############
..#...#...#..
..#####...^..
)";
inline constexpr auto expected_alignment = Result{76};
inline constexpr auto path_view          = R"(#######...#####
#.....#...#...#
#.....#...#...#
......#...#...#
......#...###.#
......#.....#.#
^########...#.#
......#.#...#.#
......#########
........#...#..
....#########..
....#...#......
....#...#......
....#...#......
....#####......
)";
inline constexpr auto expected_path = "R,8,R,8,R,4,R,4,R,8,L,6,L,2,R,4,R,4,R,8,R,8,R,8,L,6,L,2";
inline constexpr auto expected_routine
    = "A,B,C\nR,8,R,8,R,4,R,4,R,8\nL,6,L,2,R,4,R,4,R,8\nR,8,R,8,L,6,L,2\n";

inline constexpr auto puzzle_expected_p1 = Result{8084};
inline constexpr auto puzzle_expected_p2 = Result{1119775};
} // namespace tests

} // namespace aoc::y2019::day17
