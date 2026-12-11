#pragma once
#include <aoc/cellular_automaton.hpp>
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day24.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day24 {

// Axial coordinates: x grows eastwards, y south-eastwards
using Hex = Point<isize>;

struct Walk {
    Hex  position;
    char pending; // 'n' or 's' waiting for its 'e' / 'w', else '\0'
};

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto step(
    const char vertical,
    const char horizontal
) noexcept -> Hex {
    const auto east = horizontal == 'e';
    if (vertical == 'n') { return {.x = east ? 1 : 0, .y = -1}; }
    if (vertical == 's') { return {.x = east ? 0 : -1, .y = 1}; }
    return {.x = east ? 1 : -1, .y = 0};
}
// NOLINTEND(bugprone-easily-swappable-parameters)

[[nodiscard]] constexpr auto tile_of(const std::string_view line) -> Hex {
    return std::ranges::fold_left(
               line,
               Walk{.position = {.x = 0, .y = 0}, .pending = '\0'},
               [](const Walk& walk, const char c) {
                   if (c == 'n' or c == 's') {
                       return Walk{.position = walk.position, .pending = c};
                   }
                   return Walk{.position = walk.position + step(walk.pending, c), .pending = '\0'};
               }
    ).position;
}

// Tiles flipped an odd number of times
[[nodiscard]] constexpr auto black_tiles(const std::string_view input) -> std::vector<Hex> {
    auto tiles = lines(input) | std::views::transform(tile_of) | std::ranges::to<std::vector>();
    std::ranges::sort(tiles);
    return tiles
         | std::views::chunk_by(std::ranges::equal_to{})
         | std::views::filter([](const auto& flips) {
               return std::ranges::distance(flips) % 2 == 1;
           })
         | std::views::transform([](const auto& flips) { return flips.front(); })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ssize(black_tiles(input));
}

[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const isize            days = 100
) -> Result {
    const auto black   = black_tiles(input);
    const auto extent  = std::ranges::max(black | std::views::transform([](const Hex tile) {
                                             return std::max({tile.x, -tile.x, tile.y, -tile.y});
                                         }));
    // The pattern grows by at most one tile per day
    const auto origin  = extent + days + 1;
    const auto side    = (2 * origin) + 1;
    const auto offsets = std::to_array<isize>({1, -1, side, side - 1, 1 - side, -side});
    const auto alive   = black
                     | std::views::transform([&](const Hex tile) {
                           return static_cast<usize>(((tile.y + origin) * side) + tile.x + origin);
                       })
                     | std::ranges::to<std::vector>();
    return std::ssize(
        std::ranges::fold_left(
            std::views::iota(isize{0}, days),
            alive,
            [&](const std::vector<usize>& tiles, isize) {
                return life_step(
                    tiles,
                    offsets,
                    static_cast<usize>(side * side),
                    [](const bool on, const u8 neighbour_count) {
                        return neighbour_count == 2 or (on and neighbour_count == 1);
                    }
                );
            }
        )
    );
}

namespace tests {
inline constexpr auto input                      = R"(sesenwnenenewseeswwswswwnenewsewsw
neeenesenwnwwswnenewnwwsewnenwseswesw
seswneswswsenwwnwse
nwnwneseeswswnenewneswwnewseswneseene
swweswneswnenwsewnwneneseenw
eesenwseswswnenwswnwnwsewwnwsene
sewnenenenesenwsewnenwwwse
wenwwweseeeweswwwnwwe
wsweesenenewnwwnwsenewsenwwsesesenwne
neeswseenwwswnwswswnw
nenwswwsewswnenenewsenwsenwnesesenew
enewnwewneswsewnwswenweswnenwsenwsw
sweneswneswneneenwnewenewwneswswnese
swwesenesewenwneswnwwneseswwne
enesenwswwswneneswsenwnewswseenwsese
wnwnesenesenenwwnenwsewesewsesesew
nenewswnwewswnenesenwnesewesw
eneswnwswnwsenenwnwnwwseeswneewsenese
neswnwewnwnwseenwseesewsenwsweewe
wseweeenwnesenwwwswnew
)";
inline constexpr auto expected_result_p1         = Result{10};
inline constexpr auto days                       = isize{10};
inline constexpr auto expected_result_p2_10_days = Result{37};
inline constexpr auto expected_result_p2         = Result{2208};

inline constexpr auto puzzle_expected_p1 = Result{330};
inline constexpr auto puzzle_expected_p2 = Result{3711};
} // namespace tests

} // namespace aoc::y2020::day24
