#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2024/inputs/day14.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day14 {

struct Robot {
    Result x;
    Result y;
    Result vx;
    Result vy;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Robot> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto values = integers<Result>(line);
               return Robot{
                   .x  = values.at(0),
                   .y  = values.at(1),
                   .vx = values.at(2),
                   .vy = values.at(3),
               };
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto wrap(
    const Result value,
    const Result size
) -> Result {
    return ((value % size) + size) % size;
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const Result           width  = 101,
    const Result           height = 103
) -> Result {
    auto quadrants = std::array<Result, 4>{};
    std::ranges::for_each(parse_input(input), [&](const Robot& robot) {
        const auto x = wrap(robot.x + (100 * robot.vx), width);
        const auto y = wrap(robot.y + (100 * robot.vy), height);
        if (x == width / 2 or y == height / 2) { return; }
        ++quadrants.at(
            (static_cast<usize>(x > width / 2) * 2) + static_cast<usize>(y > height / 2)
        );
    });
    return product(quadrants);
}

// Time in 0..period-1 when the coordinates are the most clustered
template <typename Coordinate>
[[nodiscard]] constexpr auto clustered(
    const std::vector<Robot>& robots,
    const Result              period,
    Coordinate                coordinate
) -> Result {
    return std::ranges::min(std::views::iota(Result{0}, period), {}, [&](const Result time) {
        const auto values = robots
                          | std::views::transform([&](const Robot& robot) {
                                return wrap(coordinate(robot, time), period);
                            })
                          | std::ranges::to<std::vector>();
        const auto count = std::ssize(values);
        const auto total = sum(values);
        // count^2 * variance
        return (count * sum(values | std::views::transform([](const Result v) { return v * v; })))
             - (total * total);
    });
}

// The tree appears when x and y are both clustered (Chinese remainder theorem)
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto width  = Result{101};
    constexpr auto height = Result{103};
    const auto     robots = parse_input(input);
    const auto     tx     = clustered(robots, width, [](const Robot& robot, const Result time) {
        return robot.x + (time * robot.vx);
    });
    const auto     ty     = clustered(robots, height, [](const Robot& robot, const Result time) {
        return robot.y + (time * robot.vy);
    });
    const auto     turns
        = *std::ranges::find_if(std::views::iota(Result{0}, height), [&](const Result k) {
              return (tx + (k * width)) % height == ty;
          });
    return tx + (turns * width);
}

namespace tests {
inline constexpr auto input              = R"(p=0,4 v=3,-3
p=6,3 v=-1,-3
p=10,3 v=-1,2
p=2,0 v=2,-1
p=0,0 v=1,3
p=3,0 v=-2,-2
p=7,6 v=-1,-3
p=3,0 v=-1,-2
p=9,3 v=2,3
p=7,3 v=-1,2
p=2,4 v=2,-3
p=9,5 v=-3,-3
)";
inline constexpr auto width              = Result{11};
inline constexpr auto height             = Result{7};
inline constexpr auto expected_result_p1 = Result{12};

inline constexpr auto puzzle_expected_p1 = Result{222208000};
inline constexpr auto puzzle_expected_p2 = Result{7623};
} // namespace tests

} // namespace aoc::y2024::day14
