#pragma once
#include <aoc/core.hpp>
#include <aoc/paragraphs.hpp>
#include <aoc/point.hpp>
#include <aoc2021/inputs/day13.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2021::day13 {

struct Fold {
    char  axis;
    isize line;
};

struct Manual {
    std::vector<Point<isize>> dots;
    std::vector<Fold>         folds;
};

[[nodiscard]] constexpr auto parse_manual(const std::string_view input) -> Manual {
    const auto blocks = paragraphs(input) | std::ranges::to<std::vector>();
    return {
        .dots = lines(blocks.at(0))
              | std::views::transform([](const std::string_view line) {
                    const auto comma = line.find(',');
                    return Point<isize>{
                        .x = parse_integer<isize>(line.substr(0, comma)),
                        .y = parse_integer<isize>(line.substr(comma + 1)),
                    };
                })
              | std::ranges::to<std::vector>(),
        .folds = lines(blocks.at(1))
               | std::views::transform([](const std::string_view line) {
                     const auto equal = line.find('=');
                     return Fold{
                         .axis = line.at(equal - 1),
                         .line = parse_integer<isize>(line.substr(equal + 1)),
                     };
                 })
               | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto fold(
    std::vector<Point<isize>> dots,
    const Fold                along
) -> std::vector<Point<isize>> {
    std::ranges::for_each(dots, [&](Point<isize>& dot) {
        auto& coordinate = along.axis == 'x' ? dot.x : dot.y;
        if (coordinate > along.line) { coordinate = (2 * along.line) - coordinate; }
    });
    std::ranges::sort(dots);
    const auto duplicates = std::ranges::unique(dots);
    dots.erase(duplicates.begin(), duplicates.end());
    return dots;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto manual = parse_manual(input);
    return std::ssize(fold(manual.dots, manual.folds.front()));
}

// The code, drawn with '#'
[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    const auto manual = parse_manual(input);
    const auto dots   = std::ranges::fold_left(manual.folds, manual.dots, fold);
    const auto width  = 1 + std::ranges::max(dots | std::views::transform(&Point<isize>::x));
    const auto height = 1 + std::ranges::max(dots | std::views::transform(&Point<isize>::y));
    return std::views::iota(isize{0}, height)
         | std::views::transform([&](const isize y) {
               return std::views::iota(isize{0}, width)
                    | std::views::transform([&](const isize x) {
                          return std::ranges::binary_search(dots, Point<isize>{.x = x, .y = y})
                                   ? '#'
                                   : '.';
                      })
                    | std::ranges::to<std::string>();
           })
         | std::views::join_with('\n')
         | std::ranges::to<std::string>();
}

namespace tests {
inline constexpr auto input              = R"(6,10
0,14
9,10
0,3
10,4
4,11
6,0
6,12
4,1
0,13
10,12
3,4
3,0
8,4
1,10
2,14
8,10
9,0

fold along y=7
fold along x=5
)";
inline constexpr auto expected_result_p1 = Result{17};
inline constexpr auto expected_result_p2 = std::string_view{"#####\n#...#\n#...#\n#...#\n#####"};

inline constexpr auto puzzle_expected_p1 = Result{671};
// Reads PCPHARKL
// clang-format off
inline constexpr auto puzzle_expected_p2 = std::string_view{
    "###...##..###..#..#..##..###..#..#.#...\n"
    "#..#.#..#.#..#.#..#.#..#.#..#.#.#..#...\n"
    "#..#.#....#..#.####.#..#.#..#.##...#...\n"
    "###..#....###..#..#.####.###..#.#..#...\n"
    "#....#..#.#....#..#.#..#.#.#..#.#..#...\n"
    "#.....##..#....#..#.#..#.#..#.#..#.####"
};
// clang-format on
} // namespace tests

} // namespace aoc::y2021::day13
