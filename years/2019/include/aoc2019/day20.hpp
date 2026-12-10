#pragma once
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc/u64_map.hpp>
#include <aoc2019/inputs/day20.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2019::day20 {

using Vector = Point<isize>;

inline constexpr auto directions = std::to_array<Vector>(
    {{.x = 0, .y = -1}, {.x = 1, .y = 0}, {.x = 0, .y = 1}, {.x = -1, .y = 0}}
);

struct Portal {
    std::string label;
    usize       cell;
    bool        outer;
};

struct Maze {
    std::vector<Portal>           portals;   // AA and ZZ included
    std::vector<std::vector<i32>> distances; // walking, between portals
};

[[nodiscard]] constexpr auto is_letter(const char cell) noexcept -> bool {
    return cell >= 'A' and cell <= 'Z';
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Maze {
    const auto rows = input
                    | std::views::split('\n')
                    | to_string_view
                    | remove_empty
                    | std::ranges::to<std::vector>();
    const auto width = std::ranges::max(rows | std::views::transform(&std::string_view::size));
    const auto grid  = Grid{
         .width  = static_cast<isize>(width),
         .height = std::ssize(rows),
         .cells  = rows
               | std::views::transform([&](const std::string_view row) {
                     return std::string{row} + std::string(width - row.size(), ' ');
                 })
               | std::views::join
               | std::ranges::to<std::string>(),
    };
    const auto index
        = [&](const Vector point) { return static_cast<usize>((point.y * grid.width) + point.x); };
    auto portals = std::vector<Portal>{};
    std::ranges::for_each(grid.points(), [&](const Vector point) {
        if (grid.at(point) != '.') { return; }
        std::ranges::for_each(directions, [&](const Vector direction) {
            const auto near = point + direction;
            if (not is_letter(grid.at(near))) { return; }
            const auto far      = near + direction;
            const auto backward = direction.x + direction.y < 0;
            portals.push_back({
                .label
                = std::string{grid.at(backward ? far : near), grid.at(backward ? near : far)},
                .cell = index(point),
                .outer
                = far.x == 0 or far.y == 0 or far.x == grid.width - 1 or far.y == grid.height - 1,
            });
        });
    });
    const auto neighbors = [&](const usize cell) {
        const auto point = grid.point_of(static_cast<isize>(cell));
        return directions
             | std::views::transform([=](const Vector direction) { return point + direction; })
             | std::views::filter([&](const Vector next) { return grid.at(next) == '.'; })
             | std::views::transform(index);
    };
    auto distances
        = portals
        | std::views::transform([&](const Portal& from) {
              const auto all = bfs_distances(grid.cells.size(), neighbors, from.cell);
              return portals
                   | std::views::transform([&](const Portal& to) { return all.at(to.cell); })
                   | std::ranges::to<std::vector>();
          })
        | std::ranges::to<std::vector>();
    return {.portals = std::move(portals), .distances = std::move(distances)};
}

// Level reached through a portal, none above the outermost level or deeper than
// the portal count, as such levels never help coming back
[[nodiscard]] constexpr auto next_level(
    const u64   level,
    const bool  outer,
    const bool  recursive,
    const usize count
) -> std::optional<u64> {
    if (not recursive) { return level; }
    if (outer) {
        if (level == 0) { return std::nullopt; }
        return level - 1;
    }
    if (level + 1 > count) { return std::nullopt; }
    return level + 1;
}

// Fewest steps from AA to ZZ; with `recursive` levels, inner portals go one level deeper
[[nodiscard]] constexpr auto shortest(
    const std::string_view input,
    const bool             recursive
) -> Result {
    const auto maze  = parse_input(input);
    const auto count = maze.portals.size();
    const auto find  = [&](const std::string_view label) {
        return index_of(maze.portals | std::views::transform(&Portal::label), label);
    };
    const auto start   = find("AA");
    const auto end     = find("ZZ");
    const auto partner = [&](const usize portal) {
        return *std::ranges::find_if(std::views::iota(usize{0}, count), [&](const usize other) {
            return other != portal
               and maze.portals.at(other).label == maze.portals.at(portal).label;
        });
    };

    using Entry     = std::pair<i32, u64>; // (-distance, level * count + portal): max-heap
    auto       best = U64Map<i32>{};
    auto       heap = std::vector<Entry>{};
    const auto push = [&](const i32 distance, const u64 state) {
        if (const auto known = best.find(state); known and *known <= distance) { return; }
        best.set(state, distance);
        heap.emplace_back(-distance, state);
        std::ranges::push_heap(heap);
    };
    push(0, start);
    auto result = Result{0};
    repeat_until([&] {
        std::ranges::pop_heap(heap);
        const auto [negative, state] = heap.back();
        heap.pop_back();
        if (best.find(state) != -negative) { return heap.empty(); }
        if (state == end) {
            result = -negative;
            return true;
        }
        const auto portal = static_cast<usize>(state % count);
        const auto level  = state / count;
        std::ranges::for_each(std::views::iota(usize{0}, count), [&](const usize next) {
            const auto walk = maze.distances.at(portal).at(next);
            if (walk <= 0 or next == start) { return; }
            if (next == end) {
                if (level == 0) { push(-negative + walk, end); }
                return;
            }
            const auto depth = next_level(level, maze.portals.at(next).outer, recursive, count);
            if (not depth) { return; }
            push(-negative + walk + 1, (*depth * count) + partner(next));
        });
        return heap.empty();
    });
    return result;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return shortest(input, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return shortest(input, true);
}

namespace tests {
inline constexpr auto input              = R"(         A           
         A           
  #######.#########  
  #######.........#  
  #######.#######.#  
  #######.#######.#  
  #######.#######.#  
  #####  B    ###.#  
BC...##  C    ###.#  
  ##.##       ###.#  
  ##...DE  F  ###.#  
  #####    G  ###.#  
  #########.#####.#  
DE..#######...###.#  
  #.#########.###.#  
FG..#########.....#  
  ###########.#####  
             Z       
             Z       
)";
inline constexpr auto expected_result_p1 = Result{23};
inline constexpr auto expected_result_p2 = Result{26};

inline constexpr auto puzzle_expected_p1 = Result{628};
inline constexpr auto puzzle_expected_p2 = Result{7506};
} // namespace tests

} // namespace aoc::y2019::day20
