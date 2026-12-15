#pragma once
#include <aoc/graph.hpp>
#include <aoc/text.hpp>
#include <aoc2026/inputs/day12.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2026::day12 {

enum class Side : u8 { top, bottom, left, right };

inline constexpr auto sides = std::array{Side::top, Side::bottom, Side::left, Side::right};

inline constexpr auto side_count = sides.size();

inline constexpr auto directions = std::array{
    std::pair{isize{-1}, isize{0}},
    std::pair{isize{1}, isize{0}},
    std::pair{isize{0}, isize{-1}},
    std::pair{isize{0}, isize{1}},
};
inline constexpr auto opposite_sides = std::array{Side::bottom, Side::top, Side::right, Side::left};
inline constexpr auto other_sides    = std::array{
    std::array{Side::bottom, Side::left, Side::right},
    std::array{Side::top, Side::left, Side::right},
    std::array{Side::top, Side::bottom, Side::right},
    std::array{Side::top, Side::bottom, Side::left},
};

[[nodiscard]] constexpr auto side_id(const Side side) -> usize { return static_cast<usize>(side); }

[[nodiscard]] constexpr auto door_index(
    const Side from,
    const Side to
) -> usize {
    return (side_id(from) * side_count) + side_id(to);
}

[[nodiscard]] constexpr auto door_positions(const usize size) -> std::array<
    usize,
    side_count> {
    const auto middle = size / 2;
    return {
        middle,
        ((size - 1) * size) + middle,
        middle * size,
        (middle * size) + (size - 1),
    };
}

[[nodiscard]] constexpr auto door_position(
    const Side  side,
    const usize size
) -> usize {
    return door_positions(size).at(side_id(side));
}

struct Neighbor {
    usize cell;
    Side  side;
};

[[nodiscard]] constexpr auto across(
    const usize cell,
    const Side  side,
    const usize size
) -> std::optional<Neighbor> {
    const auto row       = cell / size;
    const auto col       = cell % size;
    const auto index     = side_id(side);
    const auto next_row  = static_cast<isize>(row) + directions.at(index).first;
    const auto next_col  = static_cast<isize>(col) + directions.at(index).second;
    const auto dimension = static_cast<isize>(size);
    if (next_row < 0 or next_col < 0 or next_row >= dimension or next_col >= dimension) {
        return std::nullopt;
    }
    return Neighbor{
        .cell = (static_cast<usize>(next_row) * size) + static_cast<usize>(next_col),
        .side = opposite_sides.at(index),
    };
}

struct Room {
    char              name;
    usize             size;
    std::vector<char> children;
    std::vector<char> shape;
};

inline constexpr auto name_slots = usize{1} << 8U; // one slot per `unsigned char` value
using RoomLookup                 = std::array<usize, name_slots>;

[[nodiscard]] constexpr auto room_lookup(const std::vector<Room>& rooms) -> RoomLookup {
    // Unknown names point past the rooms, so using them throws
    auto lookup = RoomLookup{};
    lookup.fill(rooms.size());
    std::ranges::for_each(std::views::iota(usize{0}, rooms.size()), [&](const usize index) {
        lookup.at(static_cast<unsigned char>(rooms.at(index).name)) = index;
    });
    return lookup;
}

[[nodiscard]] constexpr auto parse_room(const auto& block) -> Room {
    const auto rows     = block | std::ranges::to<std::vector<std::string_view>>();
    const auto size     = (rows.size() - 1) / 2;
    const auto header   = rows.front();
    const auto children = rows
                        | std::views::drop(1)
                        | std::views::take(size)
                        | std::views::join
                        | std::ranges::to<std::vector<char>>();
    const auto shape = rows
                     | std::views::drop(1 + size)
                     | std::views::take(size)
                     | std::views::join
                     | std::ranges::to<std::vector<char>>();
    return {
        .name     = header.at(header.find('"') + 1),
        .size     = size,
        .children = children,
        .shape    = shape,
    };
}

[[nodiscard]] constexpr auto parse_rooms(const std::string_view input) -> std::vector<Room> {
    return lines(input)
         | std::views::chunk_by([](const std::string_view, const std::string_view next) {
               return not next.starts_with("Room");
           })
         | std::views::transform([](const auto& block) { return parse_room(block); })
         | std::ranges::to<std::vector>();
}

using DoorCosts = std::array<i64, side_count * side_count>;

// Door-to-door distances are symmetric: the right row follows from the other three
inline constexpr auto measured_sides = std::array{Side::top, Side::bottom, Side::left};

[[nodiscard]] constexpr auto mirror_costs(DoorCosts costs) -> DoorCosts {
    std::ranges::for_each(sides, [&](const Side target) {
        if (target != Side::right) {
            costs.at(door_index(Side::right, target)) = costs.at(door_index(target, Side::right));
        }
    });
    return costs;
}

[[nodiscard]] constexpr auto mundane_costs(const Room& room) -> DoorCosts {
    const auto size       = room.size;
    const auto node_count = size * size;

    const auto neighbors = [&](const usize node) {
        const auto row = static_cast<isize>(node / size);
        const auto col = static_cast<isize>(node % size);
        return std::views::iota(usize{0}, side_count)
             | std::views::transform([&](const usize direction) {
                   return std::pair{
                       row + directions.at(direction).first,
                       col + directions.at(direction).second,
                   };
               })
             | std::views::filter([&](const auto& position) {
                   const auto dimension = static_cast<isize>(size);
                   return position.first >= 0
                      and position.second >= 0
                      and position.first < dimension
                      and position.second < dimension
                      and room.shape.at(
                              (static_cast<usize>(position.first) * size)
                              + static_cast<usize>(position.second)
                          ) == '.';
               })
             | std::views::transform([&](const auto& position) {
                   return (static_cast<usize>(position.first) * size)
                        + static_cast<usize>(position.second);
               })
             | std::ranges::to<std::vector>();
    };

    auto costs = DoorCosts{};
    std::ranges::for_each(measured_sides, [&](const Side source) {
        const auto distances = bfs_distances(node_count, neighbors, door_position(source, size));
        std::ranges::for_each(sides, [&](const Side target) {
            const auto distance = distances.at(door_position(target, size));
            costs.at(door_index(source, target))
                = distance == unreached ? unreachable_cost : static_cast<i64>(distance);
        });
    });
    return mirror_costs(costs);
}

[[nodiscard]] constexpr auto expanded_costs(
    const Room&                   room,
    const std::vector<DoorCosts>& previous,
    const RoomLookup&             lookup
) -> DoorCosts {
    const auto size       = room.size;
    const auto node_count = size * size * side_count;
    const auto positions  = door_positions(size);
    const auto entries    = std::array{
        (positions.at(side_id(Side::top)) * side_count) + side_id(Side::top),
        (positions.at(side_id(Side::bottom)) * side_count) + side_id(Side::bottom),
        (positions.at(side_id(Side::left)) * side_count) + side_id(Side::left),
        (positions.at(side_id(Side::right)) * side_count) + side_id(Side::right),
    };

    const auto edges = [&](const usize node, auto&& push) {
        const auto  side        = static_cast<Side>(node % side_count);
        const auto  cell        = node / side_count;
        const auto  child       = lookup.at(static_cast<unsigned char>(room.children.at(cell)));
        const auto& child_costs = previous.at(child);
        const auto  first       = side_id(side) * side_count;
        const auto& others      = other_sides.at(side_id(side));
        const auto  add_child   = [&](const Side other) {
            const auto cost = child_costs.at(first + side_id(other));
            if (cost != unreachable_cost) { push((cell * side_count) + side_id(other), cost); }
        };
        add_child(others.at(0));
        add_child(others.at(1));
        add_child(others.at(2));

        if (const auto crossing = across(cell, side, size); crossing.has_value()) {
            push((crossing->cell * side_count) + side_id(crossing->side), 1);
        }
    };

    auto costs = DoorCosts{};
    std::ranges::for_each(measured_sides, [&](const Side source) {
        const auto distances
            = dijkstra_costs(node_count, edges, std::vector<usize>{entries.at(side_id(source))});
        std::ranges::for_each(sides, [&](const Side target) {
            costs.at(door_index(source, target)) = distances.at(entries.at(side_id(target)));
        });
    });
    return mirror_costs(costs);
}

inline constexpr auto expansion_count = usize{8}; // puzzle statement

[[nodiscard]] constexpr auto solve(
    const std::string_view input,
    const usize            expansions
) -> Result {
    const auto rooms  = parse_rooms(input);
    const auto lookup = room_lookup(rooms);
    auto costs = rooms | std::views::transform(mundane_costs) | std::ranges::to<std::vector>();

    // The costs start at the mundane rooms, one level below expansion 0
    std::ranges::for_each(std::views::iota(usize{0}, expansions + 1), [&](const usize) {
        costs = rooms
              | std::views::transform([&](const Room& room) {
                    return expanded_costs(room, costs, lookup);
                })
              | std::ranges::to<std::vector>();
    });

    const auto terminal = lookup.at(static_cast<unsigned char>('T'));
    return costs.at(terminal).at(door_index(Side::left, Side::right));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return solve(input, expansion_count);
}

[[nodiscard]] constexpr auto part2([[maybe_unused]] std::string_view input) -> Result { return 0; }

namespace tests {
inline constexpr auto input                        = R"(Room "T":

92tt9
2929t
TTt2T
ttt29
99t9t

##.##
##..#
..#..
#...#
##.##


Room "t":

t9tt9
9t2tt
t9t9t
tt22t
9tt29

##.##
##..#
..#..
#..##
##.##


Room "9":

92229
ttt9t
t2ttt
t9t29
9tt9t

##.##
###.#
..#..
#.###
##.##


Room "2":

92299
222t2
222t2
9t222
29229

##.##
#..##
..#..
##..#
##.##
)";
inline constexpr auto expected_result_p1           = Result{19472200};
inline constexpr auto expected_result_p2           = Result{0};
inline constexpr auto expected_result_no_expansion = Result{40};

inline constexpr auto puzzle_expected_p1 = Result{814758789113324};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2026::day12
