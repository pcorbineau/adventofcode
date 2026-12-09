#pragma once
#include <aoc/core.hpp>
#include <aoc/graph.hpp>
#include <aoc/integers.hpp>
#include <aoc/orthogonal.hpp>
#include <aoc2024/inputs/day18.hpp>

#include <algorithm>
#include <iterator>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2024::day18 {

[[nodiscard]] constexpr auto parse_input(const std::string_view input)
    -> std::vector<Point<isize>> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto values = integers<isize>(line);
               return Point<isize>{.x = values.front(), .y = values.back()};
           })
         | std::ranges::to<std::vector>();
}

// Steps from the top left to the bottom right corner once `count` bytes fell
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto steps(
    const std::vector<Point<isize>>& bytes,
    const isize                      size,
    const usize                      count
) -> i32 {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    auto grid = Grid{
        .width  = size,
        .height = size,
        .cells  = std::string(static_cast<usize>(size * size), '.'),
    };
    std::ranges::for_each(bytes | std::views::take(count), [&](const Point<isize> byte) {
        grid.at(byte) = '#';
    });
    const auto distances = bfs_distances(
        grid.cells.size(),
        [&](const usize index) {
            const auto point = grid.point_of(static_cast<isize>(index));
            return orthogonal
                 | std::views::transform([=](const Point<isize> step) { return point + step; })
                 | std::views::filter([&](const Point<isize> next) {
                       return grid.contains(next) and grid.at(next) != '#';
                   })
                 | std::views::transform([&](const Point<isize> next) {
                       return cell_index(grid, next);
                   });
        },
        0
    );
    return distances.back();
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const isize            size  = 71,
    const usize            count = 1024
) -> Result {
    return steps(parse_input(input), size, count);
}

// Binary search of the first byte cutting the path, as written in the input
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const isize            size = 71
) -> std::string {
    const auto bytes  = parse_input(input);
    const auto counts = std::views::iota(usize{0}, bytes.size() + 1);
    const auto count  = *std::ranges::partition_point(counts, [&](const usize n) {
        return steps(bytes, size, n) != unreached;
    });
    return std::string{*std::ranges::next(lines(input).begin(), static_cast<isize>(count - 1))};
}

namespace tests {
inline constexpr auto input              = R"(5,4
4,2
4,5
3,0
2,1
6,3
2,4
1,5
0,6
3,3
2,6
5,1
1,2
5,5
2,5
6,5
1,4
0,4
6,4
1,1
6,1
1,0
0,5
1,6
2,0
)";
inline constexpr auto size               = isize{7};
inline constexpr auto count              = usize{12};
inline constexpr auto expected_result_p1 = Result{22};
inline constexpr auto expected_result_p2 = std::string_view{"6,1"};

inline constexpr auto puzzle_expected_p1 = Result{360};
inline constexpr auto puzzle_expected_p2 = std::string_view{"58,62"};
} // namespace tests

} // namespace aoc::y2024::day18
