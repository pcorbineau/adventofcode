#pragma once
#include <aoc/point.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day20.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2020::day20 {

// Square grid of `side` x `side` characters, row-major
struct Square {
    usize       side;
    std::string cells;

    [[nodiscard]] constexpr auto
    at(const usize row,
       const usize column) const -> char {
        return cells.at((row * side) + column);
    }

    [[nodiscard]] constexpr auto row(const usize index) const -> std::string {
        return cells.substr(index * side, side);
    }

    [[nodiscard]] constexpr auto column(const usize index) const -> std::string {
        return std::views::iota(usize{0}, side)
             | std::views::transform([&](const usize r) { return at(r, index); })
             | std::ranges::to<std::string>();
    }

    [[nodiscard]] constexpr auto top() const -> std::string { return row(0); }
    [[nodiscard]] constexpr auto bottom() const -> std::string { return row(side - 1); }
    [[nodiscard]] constexpr auto left() const -> std::string { return column(0); }
    [[nodiscard]] constexpr auto right() const -> std::string { return column(side - 1); }

    // One of the 8 rotations / reflections: bit 2 transposes, bits 0 and 1 flip
    [[nodiscard]] constexpr auto oriented(const usize orientation) const -> Square {
        return {
            .side  = side,
            .cells = std::views::iota(usize{0}, side * side)
                   | std::views::transform([&](const usize index) {
                         auto r = index / side;
                         auto c = index % side;
                         if ((orientation & 4U) != 0) { std::swap(r, c); }
                         if ((orientation & 1U) != 0) { r = side - 1 - r; }
                         if ((orientation & 2U) != 0) { c = side - 1 - c; }
                         return at(r, c);
                     })
                   | std::ranges::to<std::string>(),
        };
    }

    [[nodiscard]] constexpr auto orientations() const -> std::vector<Square> {
        return std::views::iota(usize{0}, usize{8})
             | std::views::transform([this](const usize orientation) {
                   return oriented(orientation);
               })
             | std::ranges::to<std::vector>();
    }

    // First orientation satisfying `predicate`
    [[nodiscard]] constexpr auto oriented_to(auto predicate) const -> Square {
        const auto all = orientations();
        return *std::ranges::find_if(all, predicate);
    }
};

struct Tile {
    Result id;
    Square square;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Tile> {
    return paragraphs(input)
         | std::views::transform([](const std::string_view block) {
               const auto rows
                   = lines(block) | std::views::drop(1) | std::ranges::to<std::vector>();
               return Tile{
                   .id     = parse_integer<Result>(block.substr(std::string_view{"Tile "}.size())),
                   .square = {
                       .side  = rows.size(),
                       .cells = rows | std::views::join | std::ranges::to<std::string>(),
                   },
               };
           })
         | std::ranges::to<std::vector>();
}

// An edge read in either direction
[[nodiscard]] constexpr auto canonical(const std::string& edge) -> std::string {
    auto reversed = edge;
    std::ranges::reverse(reversed);
    return std::min(edge, reversed);
}

[[nodiscard]] constexpr auto edges(const Square& square) -> std::array<
    std::string,
    4> {
    return {
        canonical(square.top()),
        canonical(square.bottom()),
        canonical(square.left()),
        canonical(square.right()),
    };
}

// Every canonical edge of every tile, sorted
[[nodiscard]] constexpr auto all_edges(const std::vector<Tile>& tiles) -> std::vector<std::string> {
    auto all = tiles
             | std::views::transform([](const Tile& tile) { return edges(tile.square); })
             | std::views::join
             | std::ranges::to<std::vector>();
    std::ranges::sort(all);
    return all;
}

// Edges shared by no other tile are on the border of the image
[[nodiscard]] constexpr auto is_border(
    const std::vector<std::string>& all,
    const std::string&              edge
) -> bool {
    return std::ranges::size(std::ranges::equal_range(all, canonical(edge))) == 1;
}

[[nodiscard]] constexpr auto is_corner(
    const std::vector<std::string>& all,
    const Tile&                     tile
) -> bool {
    return std::ranges::count_if(
               edges(tile.square),
               [&](const std::string& edge) { return is_border(all, edge); }
           )
        == 2;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto tiles = parse_input(input);
    const auto all   = all_edges(tiles);
    return product(
        tiles
        | std::views::filter([&](const Tile& tile) { return is_corner(all, tile); })
        | std::views::transform(&Tile::id)
    );
}

// Tiles per row of the square image
[[nodiscard]] constexpr auto image_width(const usize tiles) -> usize {
    return *std::ranges::find_if(std::views::iota(usize{1}), [&](const usize w) {
        return w * w >= tiles;
    });
}

struct Placed {
    usize  tile;
    Square square;
};

// Tiles placed row by row from a corner, each one matching its left or top neighbour
[[nodiscard]] constexpr auto assemble(const std::vector<Tile>& tiles) -> std::vector<Placed> {
    const auto all    = all_edges(tiles);
    const auto width  = image_width(tiles.size());
    const auto corner = index_of(
        tiles | std::views::transform([&](const Tile& tile) { return is_corner(all, tile); }),
        true
    );
    auto placed = std::vector<Placed>{};
    placed.push_back({
        .tile   = corner,
        .square = tiles.at(corner).square.oriented_to([&](const Square& square) {
            return is_border(all, square.top()) and is_border(all, square.left());
        }),
    });
    std::ranges::for_each(std::views::iota(usize{1}, tiles.size()), [&](const usize position) {
        const auto  first_column = position % width == 0;
        const auto& neighbour    = placed.at(first_column ? position - width : position - 1);
        const auto  edge = first_column ? neighbour.square.bottom() : neighbour.square.right();
        const auto  next = index_of(
            std::views::iota(usize{0}, tiles.size()) | std::views::transform([&](const usize tile) {
                return tile != neighbour.tile
                   and std::ranges::contains(edges(tiles.at(tile).square), canonical(edge));
            }),
            true
        );
        placed.push_back({
            .tile   = next,
            .square = tiles.at(next).square.oriented_to([&](const Square& square) {
                return (first_column ? square.top() : square.left()) == edge;
            }),
        });
    });
    return placed;
}

// The tiles without their borders
[[nodiscard]] constexpr auto image(const std::vector<Placed>& placed) -> Square {
    const auto inner = placed.front().square.side - 2;
    const auto width = image_width(placed.size());
    const auto side  = width * inner;
    return {
        .side  = side,
        .cells = std::views::iota(usize{0}, side * side)
               | std::views::transform([&](const usize index) {
                     const auto r = index / side;
                     const auto c = index % side;
                     return placed.at(((r / inner) * width) + (c / inner))
                         .square.at((r % inner) + 1, (c % inner) + 1);
                 })
               | std::ranges::to<std::string>(),
    };
}

// clang-format off
inline constexpr auto monster = std::to_array<std::string_view>({
    "                  # ",
    "#    ##    ##    ###",
    " #  #  #  #  #  #   ",
});
// clang-format on

[[nodiscard]] constexpr auto monster_points() -> std::vector<Point<usize>> {
    return std::views::cartesian_product(
               std::views::iota(usize{0}, monster.size()),
               std::views::iota(usize{0}, monster.front().size())
           )
         | std::views::filter([](const auto& point) {
               const auto [r, c] = point;
               return monster.at(r).at(c) == '#';
           })
         | std::views::transform([](const auto& point) {
               const auto [r, c] = point;
               return Point<usize>{.x = c, .y = r};
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto count_monsters(const Square& sea) -> Result {
    const auto points = monster_points();
    return static_cast<Result>(std::ranges::count_if(
        std::views::cartesian_product(
            std::views::iota(usize{0}, sea.side - monster.size() + 1),
            std::views::iota(usize{0}, sea.side - monster.front().size() + 1)
        ),
        [&](const auto& corner) {
            const auto [r, c] = corner;
            return std::ranges::all_of(points, [&](const Point<usize> point) {
                return sea.at(r + point.y, c + point.x) == '#';
            });
        }
    ));
}

// Monsters do not overlap
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto sea = image(assemble(parse_input(input)));
    const auto monsters
        = std::ranges::max(sea.orientations() | std::views::transform(count_monsters));
    return std::ranges::count(sea.cells, '#') - (monsters * std::ssize(monster_points()));
}

namespace tests {
inline constexpr auto input              = R"(Tile 2311:
..##.#..#.
##..#.....
#...##..#.
####.#...#
##.##.###.
##...#.###
.#.#.#..##
..#....#..
###...#.#.
..###..###

Tile 1951:
#.##...##.
#.####...#
.....#..##
#...######
.##.#....#
.###.#####
###.##.##.
.###....#.
..#.#..#.#
#...##.#..

Tile 1171:
####...##.
#..##.#..#
##.#..#.#.
.###.####.
..###.####
.##....##.
.#...####.
#.##.####.
####..#...
.....##...

Tile 1427:
###.##.#..
.#..#.##..
.#.##.#..#
#.#.#.##.#
....#...##
...##..##.
...#.#####
.#.####.#.
..#..###.#
..##.#..#.

Tile 1489:
##.#.#....
..##...#..
.##..##...
..#...#...
#####...#.
#..#.#.#.#
...#.#.#..
##.#...##.
..##.##.##
###.##.#..

Tile 2473:
#....####.
#..#.##...
#.##..#...
######.#.#
.#...#.#.#
.#########
.###.#..#.
########.#
##...##.#.
..###.#.#.

Tile 2971:
..#.#....#
#...###...
#.#.###...
##.##..#..
.#####..##
.#..####.#
#..#.#..#.
..####.###
..#.#.###.
...#.#.#.#

Tile 2729:
...#.#.#.#
####.#....
..#.#.....
....#..#.#
.##..##.#.
.#.####...
####.#.#..
##.####...
##..#.##..
#.##...##.

Tile 3079:
#.#.#####.
.#..######
..#.......
######....
####.#..#.
.#...#.##.
#.#####.##
..#.###...
..#.......
..#.###...
)";
inline constexpr auto expected_result_p1 = Result{20899048083289};
inline constexpr auto expected_result_p2 = Result{273};

inline constexpr auto puzzle_expected_p1 = Result{11788777383197};
inline constexpr auto puzzle_expected_p2 = Result{2242};
} // namespace tests

} // namespace aoc::y2020::day20
