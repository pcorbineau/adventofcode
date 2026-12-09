#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day09.hpp>
#include <aoc2026/point.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace aoc2026::day09 {

// Every tile of the mainboard; bit `i` of `Shapes` stands for `tiles[i]`
inline constexpr std::string_view tiles = "|-F7LJ#";

// Base print time of each tile, in microseconds
inline constexpr std::array<Result, tiles.size()> base_print_times{
    2,
    3,
    5,
    7,
    11,
    13,
    0,
};

// Set of tiles a position can still be
using Shapes = u32;

[[nodiscard]] constexpr auto shapes_of(const std::string_view chars) -> Shapes {
    return std::ranges::fold_left(chars, Shapes{0}, [](const Shapes acc, const char tile) {
        return acc | (Shapes{1} << index_of(tiles, tile));
    });
}

inline constexpr Shapes any_trace   = shapes_of("|-F7LJ");
inline constexpr Shapes obstruction = shapes_of("#");

// A move to an adjacent tile, with the traces linking the two tiles together
struct Step {
    Point<isize> offset;
    Shapes       outgoing; // traces of the current tile connecting towards the step
    Shapes       incoming; // traces of the adjacent tile connecting back
};

inline constexpr std::array steps{
    Step{.offset = {.x = 0, .y = -1}, .outgoing = shapes_of("|LJ"), .incoming = shapes_of("|F7")},
    Step{.offset = {.x = 0, .y = 1},  .outgoing = shapes_of("|F7"), .incoming = shapes_of("|LJ")},
    Step{.offset = {.x = 1, .y = 0},  .outgoing = shapes_of("-FL"), .incoming = shapes_of("-7J")},
    Step{.offset = {.x = -1, .y = 0}, .outgoing = shapes_of("-7J"), .incoming = shapes_of("-FL")},
};

[[nodiscard]] constexpr auto reversed(const Step& step) noexcept -> Step {
    return {
        .offset   = {.x = -step.offset.x, .y = -step.offset.y},
        .outgoing = step.incoming,
        .incoming = step.outgoing,
    };
}

[[nodiscard]] constexpr auto tile_indices(const Shapes shapes) {
    return std::views::iota(usize{0}, tiles.size())
         | std::views::filter([shapes](const usize tile) { return ((shapes >> tile) & 1U) != 0; });
}

[[nodiscard]] constexpr auto is_known(const Shapes shapes) noexcept -> bool {
    return std::has_single_bit(shapes);
}

[[nodiscard]] constexpr auto is_known_trace(const Shapes shapes) noexcept -> bool {
    return is_known(shapes) && shapes != obstruction;
}

[[nodiscard]] constexpr auto tile_of(const Shapes shapes) noexcept -> usize {
    return static_cast<usize>(std::countr_zero(shapes));
}

// Calls `done` until it returns true, in place of a raw loop
constexpr auto repeat_until(auto&& done) -> void {
    std::ignore = std::ranges::find_if(std::views::iota(usize{0}), [&](usize) { return done(); });
}

struct Mainboard {
    isize               width;
    isize               height;
    std::vector<Shapes> shapes;

    [[nodiscard]] constexpr auto positions() const {
        return std::views::iota(isize{0}, width * height);
    }

    [[nodiscard]] constexpr auto at(const isize position) -> Shapes& {
        return shapes.at(static_cast<usize>(position));
    }

    [[nodiscard]] constexpr auto at(const isize position) const -> Shapes {
        return shapes.at(static_cast<usize>(position));
    }

    // Adjacent position one `step` away, if it is on the board
    [[nodiscard]] constexpr auto neighbour(
        const isize position,
        const Step& step
    ) const -> std::optional<isize> {
        const auto next = Point<isize>{.x = position % width, .y = position / width} + step.offset;
        if (next.x < 0 || next.y < 0 || next.x >= width || next.y >= height) {
            return std::nullopt;
        }
        return (next.y * width) + next.x;
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Mainboard {
    const auto rows = lines(input) | std::ranges::to<std::vector>();
    return {
        .width  = std::ssize(rows.front()),
        .height = std::ssize(rows),
        .shapes = rows
                | std::views::join
                | std::views::transform([](const char tile) {
                      return tile == '.' ? any_trace : shapes_of({&tile, 1});
                  })
                | std::ranges::to<std::vector>(),
    };
}

// Mainboard drawn like the puzzle, with '.' for traces that aren't known yet
[[nodiscard]] constexpr auto to_string(const Mainboard& board) -> std::string {
    return (board.shapes
            | std::views::transform([](const Shapes shapes) {
                  return is_known(shapes) ? tiles.at(tile_of(shapes)) : '.';
              })
            | std::views::chunk(board.width)
            | std::views::join_with('\n')
            | std::ranges::to<std::string>())
         + '\n';
}

// Keeps the `shapes` whose link through `step` can be matched by the `neighbour`
[[nodiscard]] constexpr auto narrow(
    const Shapes shapes,
    const Step&  step,
    const Shapes neighbour
) noexcept -> Shapes {
    const bool can_link  = (neighbour & step.incoming) != 0;
    const bool can_avoid = (neighbour & ~step.incoming) != 0;
    return shapes & ((can_link ? step.outgoing : 0U) | (can_avoid ? ~step.outgoing : 0U));
}

// Narrows the neighbours of each `pending` position until nothing changes.
// Returns false if some position is left without any possible shape.
[[nodiscard]] constexpr auto deduce(
    Mainboard&         board,
    std::vector<isize> pending
) -> bool {
    bool consistent = true;
    repeat_until([&] {
        if (pending.empty() || !consistent) { return true; }
        const auto position = pending.back();
        pending.pop_back();
        std::ranges::for_each(steps, [&](const Step& step) {
            const auto other  = board.neighbour(position, step);
            const auto target = other.value_or(position);
            const auto shapes = other ? narrow(board.at(target), reversed(step), board.at(position))
                                      : narrow(board.at(position), step, obstruction);
            consistent        = consistent && shapes != 0;
            if (shapes != board.at(target)) {
                board.at(target) = shapes;
                pending.push_back(target);
            }
        });
        return false;
    });
    return consistent;
}

// Part 1: every damaged trace that could only possibly be a single shape
[[nodiscard]] constexpr auto deduced(Mainboard board) -> Mainboard {
    std::ignore = deduce(board, board.positions() | std::ranges::to<std::vector>());
    return board;
}

// True if known traces already close a loop that leaves other traces outside
[[nodiscard]] constexpr auto has_partial_loop(const Mainboard& board) -> bool {
    const auto traces
        = std::ranges::count_if(board.shapes, [](Shapes s) { return s != obstruction; });
    std::vector visited(board.shapes.size(), false);

    return std::ranges::any_of(board.positions(), [&](const isize start) {
        if (visited.at(static_cast<usize>(start)) || !is_known_trace(board.at(start))) {
            return false;
        }
        std::optional<isize> previous;
        isize                current = start;
        isize                length  = 0;
        bool                 closed  = false;
        repeat_until([&] {
            visited.at(static_cast<usize>(current)) = true;
            ++length;
            const auto step = *std::ranges::find_if(steps, [&](const Step& s) {
                return (board.at(current) & s.outgoing) != 0
                    && board.neighbour(current, s) != previous;
            });
            const auto next = board.neighbour(current, step);
            closed          = next == start;
            if (closed
                || !next
                || !is_known_trace(board.at(*next))
                || visited.at(static_cast<usize>(*next))) {
                return true;
            }
            previous = current;
            current  = *next;
            return false;
        });
        return closed && length != traces;
    });
}

// Part 2: guesses the remaining damaged traces until they form a single closed loop
[[nodiscard]] constexpr auto repaired(Mainboard board) -> std::optional<Mainboard> {
    std::vector<Mainboard>   candidates{std::move(board)};
    std::optional<Mainboard> solution;
    repeat_until([&] {
        if (candidates.empty()) { return true; }
        auto current = std::move(candidates.back());
        candidates.pop_back();
        if (has_partial_loop(current)) { return false; }

        auto unknown = current.positions()
                     | std::views::filter([&](isize p) { return !is_known(current.at(p)); });
        if (std::ranges::empty(unknown)) {
            solution = std::move(current);
            return true;
        }
        const auto position = *std::ranges::min_element(unknown, {}, [&](isize p) {
            return std::popcount(current.at(p));
        });
        std::ranges::for_each(tile_indices(current.at(position)), [&](const usize tile) {
            auto guess         = current;
            guess.at(position) = Shapes{1} << tile;
            if (deduce(guess, {position})) { candidates.push_back(std::move(guess)); }
        });
        return false;
    });
    return solution;
}

[[nodiscard]] constexpr auto position_factor(
    const isize x,
    const isize y
) noexcept -> Result {
    return 1 + y + (1000 * x);
}

// Total print time of the known traces
[[nodiscard]] constexpr auto print_time(const Mainboard& board) -> Result {
    return sum(
        board.positions()
        | std::views::filter([&](isize p) { return is_known(board.at(p)); })
        | std::views::transform([&](const isize p) {
              return base_print_times.at(tile_of(board.at(p)))
                   * position_factor(p % board.width, p / board.width);
          })
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return print_time(deduced(parse_input(input)));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return repaired(deduced(parse_input(input))).transform(print_time).value_or(0);
}

namespace tests {
inline constexpr auto input_1 = R"(...#..
......
F...F.
L..7..
......
...#..
)";
inline constexpr auto input_2 = R"(F-7
|#|
L-J
)";
inline constexpr auto input_3 = R"(..........
.|.F..|...
..|....-..
...L.F-..J
L...#...-.
.....-...|
..7#L..|..
|.........
..||..-.-.
..........
)";

inline constexpr auto deduced_1 = R"(F-7#F7
L.....
F..JF.
L..7..
F.....
L-J#LJ
)";
inline constexpr auto deduced_2 = input_2;
inline constexpr auto deduced_3 = R"(F7F-.....7
|||F..|L..
..||FJL-..
...LJF-..J
L..7#L..-7
F..JF-.F7|
|F7#L..|||
|||F...JLJ
||||..---7
LJLJL----J
)";

inline constexpr auto repaired_1 = R"(F-7#F7
L7|FJ|
FJLJFJ
L7F7L7
FJ|L7|
L-J#LJ
)";
inline constexpr auto repaired_2 = input_2;
inline constexpr auto repaired_3 = R"(F7F-7F7F-7
|||FJ||L7|
||||FJL-J|
|LJLJF---J
L--7#L---7
F--JF-7F7|
|F7#L7||||
|||F7|LJLJ
|||||L---7
LJLJL----J
)";

inline constexpr auto expected_result_p1_1 = Result{290521};
inline constexpr auto expected_result_p1_2 = Result{50104};
inline constexpr auto expected_result_p1_3 = Result{1853455};
inline constexpr auto expected_result_p2_1 = Result{662985};
inline constexpr auto expected_result_p2_2 = Result{50104};
inline constexpr auto expected_result_p2_3 = Result{2663193};

inline constexpr auto puzzle_expected_p1 = Result{8028864417};
inline constexpr auto puzzle_expected_p2 = Result{8755174052};
} // namespace tests

} // namespace aoc2026::day09
