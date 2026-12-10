#pragma once
#include <aoc/graph.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day18.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2022::day18 {

// Cubes of a box with an empty border all around, indexed x + y * side + z * side^2
struct Droplet {
    isize              side;
    std::vector<bool>  lava;
    std::vector<isize> cubes;

    [[nodiscard]] constexpr auto neighbors(const isize cube) const -> std::vector<isize> {
        const auto strides = std::array{isize{1}, side, side * side};
        return strides
             | std::views::transform([&](const isize stride) {
                   const auto coordinate = (cube / stride) % side;
                   return std::array{
                       coordinate > 0 ? cube - stride : -1,
                       coordinate + 1 < side ? cube + stride : -1,
                   };
               })
             | std::views::join
             | std::views::filter([](const isize next) { return next >= 0; })
             | std::ranges::to<std::vector>();
    }
};

[[nodiscard]] constexpr auto parse_droplet(const std::string_view input) -> Droplet {
    const auto points
        = lines(input)
        | std::views::transform([](const std::string_view line) {
              return split(line, ',') | to_integer<isize> | std::ranges::to<std::vector>();
          })
        | std::ranges::to<std::vector>();
    const auto side  = std::ranges::max(points | std::views::join) + 3;
    auto       cubes = points
               | std::views::transform([side](const auto& point) {
                     return (point.at(0) + 1)
                          + ((point.at(1) + 1) * side)
                          + ((point.at(2) + 1) * side * side);
                 })
               | std::ranges::to<std::vector>();
    auto lava = std::vector<bool>(static_cast<usize>(side * side * side));
    std::ranges::for_each(cubes, [&](const isize cube) {
        lava.at(static_cast<usize>(cube)) = true;
    });
    return {.side = side, .lava = std::move(lava), .cubes = std::move(cubes)};
}

// Faces of lava cubes touching a cell for which `counts` holds
template <typename Predicate>
[[nodiscard]] constexpr auto faces(
    const Droplet& droplet,
    Predicate      counts
) -> Result {
    return sum(droplet.cubes | std::views::transform([&](const isize cube) {
                   return std::ranges::count_if(droplet.neighbors(cube), counts);
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto droplet = parse_droplet(input);
    return faces(droplet, [&](const isize next) {
        return not droplet.lava.at(static_cast<usize>(next));
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto droplet = parse_droplet(input);
    const auto outside = bfs_distances(
        droplet.lava.size(),
        [&](const usize cell) {
            return droplet.neighbors(static_cast<isize>(cell))
                 | std::views::filter([&](const isize next) {
                       return not droplet.lava.at(static_cast<usize>(next));
                   })
                 | std::ranges::to<std::vector>();
        },
        0
    );
    return faces(droplet, [&](const isize next) {
        return outside.at(static_cast<usize>(next)) != unreached;
    });
}

namespace tests {
inline constexpr auto input              = R"(2,2,2
1,2,2
3,2,2
2,1,2
2,3,2
2,2,1
2,2,3
2,2,4
2,2,6
1,2,5
3,2,5
2,1,5
2,3,5
)";
inline constexpr auto expected_result_p1 = Result{64};
inline constexpr auto expected_result_p2 = Result{58};

inline constexpr auto puzzle_expected_p1 = Result{3470};
inline constexpr auto puzzle_expected_p2 = Result{1986};
} // namespace tests

} // namespace aoc::y2022::day18
