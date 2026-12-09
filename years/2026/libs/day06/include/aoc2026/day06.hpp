#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/graph.hpp>
#include <aoc2026/inputs/day06.hpp>
#include <aoc2026/point.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc2026::day06 {

// The manual is an undirected square grid graph; each line lists a light and
// some of its neighbours.

using LightId     = u16;
using Coordinates = Point<i32>;

// "light-neighbor,neighbor,..."
struct WireList {
    LightId              light;
    std::vector<LightId> neighbors;
    constexpr auto       operator==(const WireList&) const -> bool = default;
};

[[nodiscard]] constexpr auto parse_wire_list(std::string_view line) -> WireList {
    const auto dash = line.find('-');
    return {
        .light = parse_integer<LightId>(line.substr(0, dash)),
        .neighbors
        = split(line.substr(dash + 1), ',') | to_integer<LightId> | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto parse_input(std::string_view input) -> std::vector<WireList> {
    return lines(input) | std::views::transform(parse_wire_list) | std::ranges::to<std::vector>();
}

struct GridGraph {
    // Indexed by light ID; IDs absent from the manual stay empty
    std::vector<std::vector<LightId>> neighbors_by_light;
    // Sorted IDs of the lights present (not contiguous)
    std::vector<LightId>              lights;

    [[nodiscard]] constexpr auto distances_from(const LightId source) const -> std::vector<i32> {
        const auto neighbors
            = [this](const usize light) { return std::views::all(neighbors_by_light.at(light)); };
        return bfs_distances(neighbors_by_light.size(), neighbors, source);
    }
};

[[nodiscard]] constexpr auto build_grid_graph(const std::vector<WireList>& wire_lists)
    -> GridGraph {
    auto graph = GridGraph{
        .neighbors_by_light = {},
        .lights             = wire_lists
                | std::views::transform(&WireList::neighbors)
                | std::views::join
                | std::ranges::to<std::vector>(),
    };
    graph.lights.append_range(wire_lists | std::views::transform(&WireList::light));
    std::ranges::sort(graph.lights);
    const auto duplicates = std::ranges::unique(graph.lights);
    graph.lights.erase(duplicates.begin(), duplicates.end());
    if (graph.lights.empty()) { return graph; }

    graph.neighbors_by_light.resize(static_cast<usize>(graph.lights.back()) + 1);
    // Undirected, without duplicates: corners are found by their degree of 2
    const auto connect = [&graph](const LightId from, const LightId to) {
        auto& neighbors = graph.neighbors_by_light.at(from);
        if (not std::ranges::contains(neighbors, to)) { neighbors.push_back(to); }
    };
    std::ranges::for_each(wire_lists, [&connect](const WireList& wire_list) {
        std::ranges::for_each(wire_list.neighbors, [&](const LightId neighbor) {
            connect(wire_list.light, neighbor);
            connect(neighbor, wire_list.light);
        });
    });
    return graph;
}

// The middle light minimises the greatest distance to any other light
[[nodiscard]] constexpr auto find_middle_light(const GridGraph& graph) -> LightId {
    const auto eccentricity_and_light = [&graph](const LightId light) {
        return std::pair{std::ranges::max(graph.distances_from(light)), light};
    };
    return std::ranges::min(graph.lights | std::views::transform(eccentricity_and_light)).second;
}

[[nodiscard]] constexpr auto part1(std::string_view input) -> Result {
    return find_middle_light(build_grid_graph(parse_input(input)));
}

// A symmetry of the square lattice: (x, y) -> (xx*x + xy*y, yx*x + yy*y).
struct Orientation {
    i32 xx;
    i32 xy;
    i32 yx;
    i32 yy;
};

// clang-format off
inline constexpr std::array<Orientation, 8> square_orientations = {
    Orientation{.xx = 1,  .xy = 0,  .yx = 0,  .yy = 1 },
    Orientation{.xx = 1,  .xy = 0,  .yx = 0,  .yy = -1},
    Orientation{.xx = -1, .xy = 0,  .yx = 0,  .yy = 1 },
    Orientation{.xx = -1, .xy = 0,  .yx = 0,  .yy = -1},
    Orientation{.xx = 0,  .xy = 1,  .yx = 1,  .yy = 0 },
    Orientation{.xx = 0,  .xy = 1,  .yx = -1, .yy = 0 },
    Orientation{.xx = 0,  .xy = -1, .yx = 1,  .yy = 0 },
    Orientation{.xx = 0,  .xy = -1, .yx = -1, .yy = 0 },
};
// clang-format on

[[nodiscard]] constexpr auto apply_orientation(
    const Orientation& orientation,
    const Coordinates& point
) noexcept -> Coordinates {
    return {
        .x = (orientation.xx * point.x) + (orientation.xy * point.y),
        .y = (orientation.yx * point.x) + (orientation.yy * point.y),
    };
}

struct Placement {
    Orientation orientation;
    Coordinates translation;
};

[[nodiscard]] constexpr auto place(
    const Coordinates& point,
    const Placement&   placement
) noexcept -> Coordinates {
    return apply_orientation(placement.orientation, point) + placement.translation;
}

// Light pinned to its final coordinates
struct Anchor {
    LightId     light;
    Coordinates target;
};

using OrientationPins = std::array<Anchor, 3>;

// Lattice coordinates of every light, up to a rotation or reflection: the
// distances to two adjacent corners give each light's position.
[[nodiscard]] constexpr auto build_lattice_coordinates(const GridGraph& graph)
    -> std::vector<Coordinates> {
    const auto corners = graph.lights
                       | std::views::filter([&graph](const LightId light) {
                             return graph.neighbors_by_light.at(light).size() == 2;
                         })
                       | std::ranges::to<std::vector>();

    const auto origin             = corners.front();
    const auto from_origin        = graph.distances_from(origin);
    const auto diameter           = std::ranges::max(from_origin);
    const auto side_length        = (diameter / 2) + 1;
    const auto is_adjacent_corner = [&](const LightId corner) {
        return corner != origin and from_origin.at(corner) == side_length - 1;
    };
    const auto second_corner = std::ranges::find_if(corners, is_adjacent_corner);
    const auto from_second
        = graph.distances_from(second_corner == corners.end() ? origin : *second_corner);

    return std::views::zip(from_origin, from_second)
         | std::views::transform([side_length](const auto& distances) {
               const auto [to_origin, to_second] = distances;
               return Coordinates{
                   .x = (to_origin + to_second - (side_length - 1)) / 2,
                   .y = (to_origin - to_second + (side_length - 1)) / 2,
               };
           })
         | std::ranges::to<std::vector>();
}

// The only symmetry and translation moving every pin onto its target
[[nodiscard]] constexpr auto find_placement(
    const std::vector<Coordinates>& coordinates,
    const OrientationPins&          pins
) -> std::optional<Placement> {
    const auto& [first_light, first_target] = pins.front();
    const auto first                        = coordinates.at(first_light);

    const auto placement_for = [&](const Orientation& orientation) {
        return Placement{
            .orientation = orientation,
            .translation = first_target - apply_orientation(orientation, first),
        };
    };
    const auto fits_every_pin = [&](const Placement& placement) {
        return std::ranges::all_of(pins, [&](const Anchor& pin) {
            return place(coordinates.at(pin.light), placement) == pin.target;
        });
    };

    auto       placements = square_orientations | std::views::transform(placement_for);
    const auto it         = std::ranges::find_if(placements, fits_every_pin);
    if (it == placements.end()) { return std::nullopt; }
    return *it;
}

// Where `target_light` lands once the grid is placed onto the pins
[[nodiscard]] constexpr auto locate_light(
    std::string_view       input,
    LightId                target_light,
    const OrientationPins& pins
) -> std::optional<Coordinates> {
    const auto coordinates = build_lattice_coordinates(build_grid_graph(parse_input(input)));
    return find_placement(coordinates, pins).transform([&](const Placement& placement) {
        return place(coordinates.at(target_light), placement);
    });
}

inline constexpr auto puzzle_orientation_pins = OrientationPins{
    Anchor{.light = 1, .target = Coordinates{.x = 47, .y = 30}},
    Anchor{.light = 2, .target = Coordinates{.x = 29, .y = 59}},
    Anchor{.light = 3, .target = Coordinates{.x = 56, .y = 35}},
};

[[nodiscard]] constexpr auto part2(std::string_view input) -> Coordinates {
    return locate_light(input, 2026, puzzle_orientation_pins)
        .value_or(Coordinates{.x = -1, .y = -1});
}

namespace tests {
// Untangled:  4--9--2
//             |  |  |
//             1--6--5
//             |  |  |
//             3--8--7
inline constexpr auto input = R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3
)";

inline constexpr auto expected_result_p1 = Result{6};

inline constexpr auto example_orientation_pins = OrientationPins{
    Anchor{.light = 1, .target = Coordinates{.x = 11, .y = 20}},
    Anchor{.light = 2, .target = Coordinates{.x = 10, .y = 22}},
    Anchor{.light = 3, .target = Coordinates{.x = 12, .y = 20}},
};
inline constexpr auto example_target_light      = LightId{7};
inline constexpr auto example_expected_position = Coordinates{.x = 12, .y = 22};

inline constexpr auto puzzle_expected_p1 = Result{1625};
inline constexpr auto puzzle_expected_p2 = Coordinates{.x = 27, .y = 54};
} // namespace tests

} // namespace aoc2026::day06
