#pragma once
#include <aoc/ocr.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day10.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2022::day10 {

inline constexpr auto screen_width  = isize{40};
inline constexpr auto screen_height = isize{6};

// Value of X during each cycle
[[nodiscard]] constexpr auto register_values(const std::string_view input) -> std::vector<isize> {
    auto values = std::vector<isize>{};
    auto x      = isize{1};
    std::ranges::for_each(lines(input), [&](const std::string_view line) {
        values.push_back(x);
        if (line.starts_with("addx")) {
            values.push_back(x);
            x += parse_integer<isize>(line.substr(std::string_view{"addx "}.size()));
        }
    });
    return values;
}

// Rows of the CRT ('#' lit), separated by '\n'
[[nodiscard]] constexpr auto render(const std::string_view input) -> std::string {
    const auto values = register_values(input);
    return std::views::iota(isize{0}, screen_width * screen_height)
         | std::views::transform([&](const isize cycle) {
               const auto offset = values.at(static_cast<usize>(cycle)) - (cycle % screen_width);
               return offset * offset <= 1 ? '#' : '.';
           })
         | std::views::chunk(screen_width)
         | std::views::join_with('\n')
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto values = register_values(input);
    return sum(std::views::iota(0, 6) | std::views::transform([&](const isize index) {
                   const auto cycle = 20 + (index * screen_width);
                   return cycle * values.at(static_cast<usize>(cycle - 1));
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return ocr(render(input));
}

namespace tests {
inline constexpr auto input              = R"(addx 15
addx -11
addx 6
addx -3
addx 5
addx -1
addx -8
addx 13
addx 4
noop
addx -1
addx 5
addx -1
addx 5
addx -1
addx 5
addx -1
addx 5
addx -1
addx -35
addx 1
addx 24
addx -19
addx 1
addx 16
addx -11
noop
noop
addx 21
addx -15
noop
noop
addx -3
addx 9
addx 1
addx -3
addx 8
addx 1
addx 5
noop
noop
noop
noop
noop
addx -36
noop
addx 1
addx 7
noop
noop
noop
addx 2
addx 6
noop
noop
noop
noop
noop
addx 1
noop
noop
addx 7
addx 1
noop
addx -13
addx 13
addx 7
noop
addx 1
addx -33
noop
noop
noop
addx 2
noop
noop
noop
addx 8
noop
addx -1
addx 2
addx 1
noop
addx 17
addx -9
addx 1
addx 1
addx -3
addx 11
noop
noop
addx 1
noop
addx 1
noop
noop
addx -13
addx -19
addx 1
addx 3
addx 26
addx -30
addx 12
addx -1
addx 3
addx 1
noop
noop
noop
addx -9
addx 18
addx 1
addx 2
noop
noop
addx 9
noop
noop
noop
addx -1
addx 2
addx -37
addx 1
addx 3
noop
addx 15
addx -21
addx 22
addx -6
addx 1
noop
addx 2
addx 1
noop
addx -10
noop
noop
addx 20
addx 1
addx 2
addx 2
addx -6
addx -11
noop
noop
noop
)";
inline constexpr auto expected_result_p1 = Result{13140};
inline constexpr auto expected_screen
    = std::string_view{"##..##..##..##..##..##..##..##..##..##..\n"
                       "###...###...###...###...###...###...###.\n"
                       "####....####....####....####....####....\n"
                       "#####.....#####.....#####.....#####.....\n"
                       "######......######......######......####\n"
                       "#######.......#######.......#######....."};

inline constexpr auto puzzle_expected_p1 = Result{12980};
inline constexpr auto puzzle_expected_p2 = std::string_view{"BRJLFULP"};
} // namespace tests

} // namespace aoc::y2022::day10
