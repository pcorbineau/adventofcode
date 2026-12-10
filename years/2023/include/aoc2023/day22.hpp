#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day22.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2023::day22 {

// x1, y1, z1, x2, y2, z2
using Brick = std::array<isize, 6>;

// Bricks directly below each brick once settled, bricks sorted by height
[[nodiscard]] constexpr auto supporters(const std::string_view input)
    -> std::vector<std::vector<usize>> {
    auto bricks = lines(input)
                | std::views::transform([](const std::string_view line) {
                      auto brick = Brick{};
                      std::ranges::copy(
                          line
                              | std::views::split('~')
                              | std::views::join_with(',')
                              | std::ranges::to<std::string>()
                              | std::views::split(',')
                              | to_string_view
                              | to_integer<isize>,
                          brick.begin()
                      );
                      return brick;
                  })
                | std::ranges::to<std::vector>();
    std::ranges::sort(bricks, {}, [](const Brick& brick) { return brick.at(2); });

    const auto width = std::ranges::max(bricks | std::views::transform([](const Brick& brick) {
                                            return brick.at(3);
                                        }))
                     + 1;
    const auto depth = std::ranges::max(bricks | std::views::transform([](const Brick& brick) {
                                            return brick.at(4);
                                        }))
                     + 1;
    // Height and brick (-1: ground) on top of each column
    auto tops = std::vector<std::pair<isize, isize>>(static_cast<usize>(width * depth), {0, -1});
    return bricks
         | std::views::enumerate
         | std::views::transform([&](const auto& numbered) {
               const auto& [id, brick] = numbered;
               const auto columns
                   = std::views::cartesian_product(
                         std::views::iota(brick.at(0), brick.at(3) + 1),
                         std::views::iota(brick.at(1), brick.at(4) + 1)
                     )
                   | std::views::transform([&](const auto& xy) {
                         return static_cast<usize>((std::get<1>(xy) * width) + std::get<0>(xy));
                     })
                   | std::ranges::to<std::vector>();
               const auto floor = std::ranges::max(
                   columns | std::views::transform([&](const usize c) { return tops.at(c).first; })
               );
               auto below = columns
                          | std::views::filter([&](const usize c) {
                                return tops.at(c).first == floor and tops.at(c).second >= 0;
                            })
                          | std::views::transform([&](const usize c) {
                                return static_cast<usize>(tops.at(c).second);
                            })
                          | std::ranges::to<std::vector>();
               std::ranges::sort(below);
               const auto [first, last] = std::ranges::unique(below);
               below.erase(first, last);
               std::ranges::for_each(columns, [&](const usize c) {
                   tops.at(c) = {floor + brick.at(5) - brick.at(2) + 1, id};
               });
               return below;
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto below = supporters(input);
    return static_cast<Result>(
        std::ranges::count_if(std::views::iota(usize{0}, below.size()), [&](const usize brick) {
            return std::ranges::none_of(below, [&](const std::vector<usize>& others) {
                return others.size() == 1 and others.front() == brick;
            });
        })
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto below = supporters(input);
    return sum(
        std::views::iota(usize{0}, below.size()) | std::views::transform([&](const usize brick) {
            auto fallen      = std::vector<u8>(below.size(), 0);
            fallen.at(brick) = 1;
            return static_cast<Result>(std::ranges::count_if(
                std::views::iota(brick + 1, below.size()),
                [&](const usize other) {
                    const auto& support = below.at(other);
                    fallen.at(other)
                        = not support.empty() and std::ranges::all_of(support, [&](const usize b) {
                              return fallen.at(b) != 0;
                          });
                    return fallen.at(other) != 0;
                }
            ));
        })
    );
}

namespace tests {
inline constexpr auto input              = R"(1,0,1~1,2,1
0,0,2~2,0,2
0,2,3~2,2,3
0,0,4~0,2,4
2,0,5~2,2,5
0,1,6~2,1,6
1,1,8~1,1,9
)";
inline constexpr auto expected_result_p1 = Result{5};
inline constexpr auto expected_result_p2 = Result{7};

inline constexpr auto puzzle_expected_p1 = Result{482};
inline constexpr auto puzzle_expected_p2 = Result{103010};
} // namespace tests

} // namespace aoc::y2023::day22
