#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc2020/inputs/day11.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2020::day11 {

inline constexpr char seat = 'L';

// For each seat, the seats seen in the 8 directions up to `reach` positions away
[[nodiscard]] constexpr auto visible_seats(
    const Grid& grid,
    const isize reach
) -> std::vector<std::vector<usize>> {
    const auto seats
        = grid.points()
        | std::views::filter([&](const Point<isize> point) { return grid.at(point) == seat; })
        | std::ranges::to<std::vector>();
    const auto cell_of = [&](const Point<isize> point) {
        return static_cast<usize>((point.y * grid.width) + point.x);
    };
    // Seat number of each cell
    auto numbers = std::vector<usize>(grid.cells.size(), 0);
    std::ranges::for_each(std::views::iota(usize{0}, seats.size()), [&](const usize number) {
        numbers.at(cell_of(seats.at(number))) = number;
    });
    return seats
         | std::views::transform([&](const Point<isize> point) {
               return neighbours
                    | std::views::transform([&](const Point<isize> direction) {
                          return std::views::iota(isize{1}, reach + 1)
                               | std::views::transform([=](const isize distance) {
                                     return point
                                          + Point<isize>{
                                              .x = direction.x * distance,
                                              .y = direction.y * distance,
                                          };
                                 })
                               | std::views::take_while([&](const Point<isize> next) {
                                     return grid.contains(next);
                                 })
                               | std::views::filter([&](const Point<isize> next) {
                                     return grid.at(next) == seat;
                                 })
                               | std::views::take(1);
                      })
                    | std::views::join
                    | std::views::transform([&](const Point<isize> next) {
                          return numbers.at(cell_of(next));
                      })
                    | std::ranges::to<std::vector>();
           })
         | std::ranges::to<std::vector>();
}

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
// Occupied seats once stable
[[nodiscard]] constexpr auto stable_occupied(
    const std::string_view input,
    const isize            reach,
    const isize            tolerance
) -> Result {
    const auto grid     = parse_grid(input);
    const auto visible  = visible_seats(grid, reach);
    auto       occupied = std::vector<u8>(visible.size(), 0);
    auto       next     = occupied;
    repeat_until([&] {
        std::ranges::for_each(std::views::iota(usize{0}, visible.size()), [&](const usize number) {
            const auto around
                = sum<isize>(visible.at(number) | std::views::transform([&](const usize other) {
                                 return occupied.at(other);
                             }));
            next.at(number)
                = static_cast<u8>(occupied.at(number) != 0 ? around < tolerance : around == 0);
        });
        std::swap(next, occupied);
        return next == occupied;
    });
    return std::ranges::count(occupied, u8{1});
}
// NOLINTEND(bugprone-easily-swappable-parameters)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return stable_occupied(input, 1, 4);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return stable_occupied(input, std::ssize(input), 5);
}

namespace tests {
inline constexpr auto input              = R"(L.LL.LL.LL
LLLLLLL.LL
L.L.L..L..
LLLL.LL.LL
L.LL.LL.LL
L.LLLLL.LL
..L.L.....
LLLLLLLLLL
L.LLLLLL.L
L.LLLLL.LL
)";
inline constexpr auto expected_result_p1 = Result{37};
inline constexpr auto expected_result_p2 = Result{26};

inline constexpr auto puzzle_expected_p1 = Result{2361};
inline constexpr auto puzzle_expected_p2 = Result{2119};
} // namespace tests

} // namespace aoc::y2020::day11
