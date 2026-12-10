#pragma once
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2026/inputs/day09.hpp>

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

namespace aoc::y2026::day09 {

// Bit `i` of `Shapes` stands for `tiles[i]`
inline constexpr std::string_view tiles = "|-F7LJ#";

// In microseconds
inline constexpr std::array<Result, tiles.size()> base_print_times{2, 3, 5, 7, 11, 13, 0};

// Set of tiles a position can still be
using Shapes = u32;

[[nodiscard]] constexpr auto shapes_of(const std::string_view chars) -> Shapes {
    return std::ranges::fold_left(chars, Shapes{0}, [](const Shapes acc, const char tile) {
        return acc | (Shapes{1} << index_of(tiles, tile));
    });
}

inline constexpr Shapes any_trace   = shapes_of("|-F7LJ");
inline constexpr Shapes obstruction = shapes_of("#");

// Move to an adjacent tile
struct Step {
    Point<isize> offset;
    Shapes       outgoing; // traces of the current tile connecting towards the step
    Shapes       incoming; // traces of the adjacent tile connecting back
};

// clang-format off
inline constexpr std::array steps{
    Step{.offset = {.x = 0, .y = -1}, .outgoing = shapes_of("|LJ"), .incoming = shapes_of("|F7")},
    Step{.offset = {.x = 0, .y = 1},  .outgoing = shapes_of("|F7"), .incoming = shapes_of("|LJ")},
    Step{.offset = {.x = 1, .y = 0},  .outgoing = shapes_of("-FL"), .incoming = shapes_of("-7J")},
    Step{.offset = {.x = -1, .y = 0}, .outgoing = shapes_of("-7J"), .incoming = shapes_of("-FL")},
};
// clang-format on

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
    return is_known(shapes) and shapes != obstruction;
}

[[nodiscard]] constexpr auto tile_of(const Shapes shapes) noexcept -> usize {
    return static_cast<usize>(std::countr_zero(shapes));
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

    [[nodiscard]] constexpr auto neighbour(
        const isize position,
        const Step& step
    ) const -> std::optional<isize> {
        const auto next = Point<isize>{.x = position % width, .y = position / width} + step.offset;
        if (next.x < 0 or next.y < 0 or next.x >= width or next.y >= height) {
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

// '.' for unknown traces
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

// Keeps the `shapes` whose link through `step` the `neighbour` can match
[[nodiscard]] constexpr auto narrow(
    const Shapes shapes,
    const Step&  step,
    const Shapes neighbour
) noexcept -> Shapes {
    const bool can_link  = (neighbour & step.incoming) != 0;
    const bool can_avoid = (neighbour & ~step.incoming) != 0;
    return shapes & ((can_link ? step.outgoing : 0U) | (can_avoid ? ~step.outgoing : 0U));
}

// Propagates constraints from `pending` positions; false on a contradiction
[[nodiscard]] constexpr auto deduce(
    Mainboard&         board,
    std::vector<isize> pending
) -> bool {
    bool consistent = true;
    repeat_until([&] {
        if (pending.empty() or not consistent) { return true; }
        const auto position = pending.back();
        pending.pop_back();
        std::ranges::for_each(steps, [&](const Step& step) {
            const auto other  = board.neighbour(position, step);
            const auto target = other.value_or(position);
            const auto shapes = other ? narrow(board.at(target), reversed(step), board.at(position))
                                      : narrow(board.at(position), step, obstruction);
            consistent        = consistent and shapes != 0;
            if (shapes != board.at(target)) {
                board.at(target) = shapes;
                pending.push_back(target);
            }
        });
        return false;
    });
    return consistent;
}

// Every trace that can only be one shape
[[nodiscard]] constexpr auto deduced(Mainboard board) -> Mainboard {
    std::ignore = deduce(board, board.positions() | std::ranges::to<std::vector>());
    return board;
}

// Board being repaired, with the chains of linked known traces
struct Repair {
    Mainboard          board;
    std::vector<isize> ends;  // other end of the chain of a chain end, -1 if not linked yet
    isize              links; // between known traces
};

// Links two chain ends; false when it closes a loop leaving other traces outside
[[nodiscard]] constexpr auto link(
    Repair&     repair,
    const isize traces,
    const isize lhs,
    const isize rhs
) -> bool {
    const auto lhs_end = repair.ends.at(static_cast<usize>(lhs));
    const auto rhs_end = repair.ends.at(static_cast<usize>(rhs));
    ++repair.links;
    if (lhs_end == rhs) { return repair.links == traces; }
    repair.ends.at(static_cast<usize>(lhs_end)) = rhs_end;
    repair.ends.at(static_cast<usize>(rhs_end)) = lhs_end;
    return true;
}

// Links a newly known trace to its linked neighbours; false on a partial loop
[[nodiscard]] constexpr auto attach(
    Repair&     repair,
    const isize traces,
    const isize position
) -> bool {
    repair.ends.at(static_cast<usize>(position)) = position;
    return std::ranges::all_of(steps, [&](const Step& step) {
        if ((repair.board.at(position) & step.outgoing) == 0) { return true; }
        const auto other = repair.board.neighbour(position, step);
        return not other
            or repair.ends.at(static_cast<usize>(*other)) < 0
            or link(repair, traces, position, *other);
    });
}

// Backtracking until every trace is known and forms a single loop
[[nodiscard]] constexpr auto repaired(Mainboard board) -> std::optional<Mainboard> {
    const auto traces
        = std::ranges::count_if(board.shapes, [](Shapes s) { return s != obstruction; });
    const auto unknown = board.positions()
                       | std::views::filter([&](isize p) { return not is_known(board.at(p)); })
                       | std::ranges::to<std::vector>();
    const auto size = board.shapes.size();
    auto root = Repair{.board = std::move(board), .ends = std::vector<isize>(size, -1), .links = 0};
    const auto attached = std::ranges::all_of(root.board.positions(), [&](const isize p) {
        return not is_known_trace(root.board.at(p)) or attach(root, traces, p);
    });
    if (not attached) { return std::nullopt; }

    std::vector<Repair>      candidates{std::move(root)};
    std::optional<Mainboard> solution;
    repeat_until([&] {
        if (candidates.empty()) { return true; }
        auto current = std::move(candidates.back());
        candidates.pop_back();

        auto open = unknown
                  | std::views::filter([&](isize p) { return not is_known(current.board.at(p)); });
        if (std::ranges::empty(open)) {
            solution = std::move(current.board);
            return true;
        }
        const auto position = *std::ranges::min_element(open, {}, [&](isize p) {
            return std::popcount(current.board.at(p));
        });
        std::ranges::for_each(tile_indices(current.board.at(position)), [&](const usize tile) {
            auto guess               = current;
            guess.board.at(position) = Shapes{1} << tile;
            if (not deduce(guess.board, {position})) { return; }
            const auto consistent = std::ranges::all_of(open, [&](const isize p) {
                return not is_known_trace(guess.board.at(p)) or attach(guess, traces, p);
            });
            if (consistent) { candidates.push_back(std::move(guess)); }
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

} // namespace aoc::y2026::day09
