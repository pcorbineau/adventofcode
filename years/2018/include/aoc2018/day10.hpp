#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc/point.hpp>
#include <aoc2018/inputs/day10.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2018::day10 {

struct Light {
    Point<Result> position;
    Point<Result> velocity;

    [[nodiscard]] constexpr auto at(const Result time) const -> Point<Result> {
        return {.x = position.x + (velocity.x * time), .y = position.y + (velocity.y * time)};
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Light> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto values = integers<Result>(line);
               return Light{
                   .position = {.x = values.at(0), .y = values.at(1)},
                   .velocity = {.x = values.at(2), .y = values.at(3)},
               };
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto height(
    const std::vector<Light>& lights,
    const Result              time
) -> Result {
    const auto [top, bottom] = std::ranges::minmax(
        lights | std::views::transform([time](const Light& light) { return light.at(time).y; })
    );
    return bottom - top;
}

// Time when the lights gather the most vertically
[[nodiscard]] constexpr auto message_time(const std::vector<Light>& lights) -> Result {
    const auto by_speed = [](const Light& light) { return light.velocity.y; };
    const auto rising   = std::ranges::min(lights, {}, by_speed);
    const auto falling  = std::ranges::max(lights, {}, by_speed);
    // The fastest rising and falling lights meet around the message
    const auto estimate
        = (rising.position.y - falling.position.y) / (falling.velocity.y - rising.velocity.y);
    return std::ranges::min(
        std::views::iota(std::max(Result{0}, estimate - 2), estimate + 3),
        {},
        [&](const Result time) { return height(lights, time); }
    );
}

// The message, one line per row of lights
[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    const auto lights = parse_input(input);
    const auto time   = message_time(lights);
    const auto positions
        = lights
        | std::views::transform([time](const Light& light) { return light.at(time); })
        | std::ranges::to<std::vector>();
    const auto [left, right]
        = std::ranges::minmax(positions | std::views::transform(&Point<Result>::x));
    const auto [top, bottom]
        = std::ranges::minmax(positions | std::views::transform(&Point<Result>::y));
    return std::views::iota(top, bottom + 1)
         | std::views::transform([&](const Result y) {
               return std::views::iota(left, right + 1)
                    | std::views::transform([&](const Result x) {
                          return std::ranges::contains(positions, Point<Result>{.x = x, .y = y})
                                   ? '#'
                                   : '.';
                      })
                    | std::ranges::to<std::string>();
           })
         | std::views::join_with('\n')
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return message_time(parse_input(input));
}

namespace tests {
inline constexpr auto input              = R"(position=< 9,  1> velocity=< 0,  2>
position=< 7,  0> velocity=<-1,  0>
position=< 3, -2> velocity=<-1,  1>
position=< 6, 10> velocity=<-2, -1>
position=< 2, -4> velocity=< 2,  2>
position=<-6, 10> velocity=< 2, -2>
position=< 1,  8> velocity=< 1, -1>
position=< 1,  7> velocity=< 1,  0>
position=<-3, 11> velocity=< 1, -2>
position=< 7,  6> velocity=<-1, -1>
position=<-2,  3> velocity=< 1,  0>
position=<-4,  3> velocity=< 2,  0>
position=<10, -3> velocity=<-1,  1>
position=< 5, 11> velocity=< 1, -2>
position=< 4,  7> velocity=< 0, -1>
position=< 8, -2> velocity=< 0,  1>
position=<15,  0> velocity=<-2,  0>
position=< 1,  6> velocity=< 1,  0>
position=< 8,  9> velocity=< 0, -1>
position=< 3,  3> velocity=<-1,  1>
position=< 0,  5> velocity=< 0, -1>
position=<-2,  2> velocity=< 2,  0>
position=< 5, -2> velocity=< 1,  2>
position=< 1,  4> velocity=< 2,  1>
position=<-2,  7> velocity=< 2, -2>
position=< 3,  6> velocity=<-1, -1>
position=< 5,  0> velocity=< 1,  0>
position=<-6,  0> velocity=< 2,  0>
position=< 5,  9> velocity=< 1, -2>
position=<14,  7> velocity=<-2,  0>
position=<-3,  6> velocity=< 2, -1>
)";
// "HI"
inline constexpr auto expected_result_p1 = std::string_view{R"(#...#..###
#...#...#.
#...#...#.
#####...#.
#...#...#.
#...#...#.
#...#...#.
#...#..###)"};
inline constexpr auto expected_result_p2 = Result{3};

// "KBJHEZCB"
inline constexpr auto puzzle_expected_p1
    = std::string_view{R"(#....#..#####......###..#....#..######..######...####...#####.
#...#...#....#......#...#....#..#............#..#....#..#....#
#..#....#....#......#...#....#..#............#..#.......#....#
#.#.....#....#......#...#....#..#...........#...#.......#....#
##......#####.......#...######..#####......#....#.......#####.
##......#....#......#...#....#..#.........#.....#.......#....#
#.#.....#....#......#...#....#..#........#......#.......#....#
#..#....#....#..#...#...#....#..#.......#.......#.......#....#
#...#...#....#..#...#...#....#..#.......#.......#....#..#....#
#....#..#####....###....#....#..######..######...####...#####.)"};
inline constexpr auto puzzle_expected_p2 = Result{10369};
} // namespace tests

} // namespace aoc::y2018::day10
