#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day17.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day17 {

inline constexpr Result eggnog = 150;

// ways.at(count).at(volume): ways to fill exactly `volume` with `count` containers
[[nodiscard]] constexpr auto ways_by_count(
    const std::string_view input,
    const Result           volume
) -> std::vector<std::vector<Result>> {
    const auto containers = lines(input) | to_integer<Result> | std::ranges::to<std::vector>();
    const auto volumes    = static_cast<usize>(volume) + 1;
    auto       ways       = std::vector(containers.size() + 1, std::vector<Result>(volumes));
    ways.at(0).at(0)      = 1;
    std::ranges::for_each(std::views::enumerate(containers), [&](const auto indexed) {
        const auto [index, size] = indexed;
        const auto capacity      = static_cast<usize>(size);
        std::ranges::for_each(
            std::views::cartesian_product(
                std::views::iota(usize{0}, static_cast<usize>(index) + 1) | std::views::reverse,
                std::views::iota(capacity, volumes)
            ),
            [&](const auto state) {
                const auto [count, filled]     = state;
                ways.at(count + 1).at(filled) += ways.at(count).at(filled - capacity);
            }
        );
    });
    return ways;
}

[[nodiscard]] constexpr auto combinations(
    const std::string_view input,
    const Result           volume
) -> Result {
    return sum(ways_by_count(input, volume) | std::views::transform([&](const auto& ways) {
                   return ways.at(static_cast<usize>(volume));
               }));
}

[[nodiscard]] constexpr auto fewest_combinations(
    const std::string_view input,
    const Result           volume
) -> Result {
    const auto ways
        = ways_by_count(input, volume) | std::views::transform([&](const auto& by_volume) {
              return by_volume.at(static_cast<usize>(volume));
          });
    return *std::ranges::find_if(ways, [](const Result count) { return count > 0; });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return combinations(input, eggnog);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return fewest_combinations(input, eggnog);
}

namespace tests {
inline constexpr auto input              = "20\n15\n10\n5\n5\n";
inline constexpr auto volume             = Result{25};
inline constexpr auto expected_result_p1 = Result{4};
inline constexpr auto expected_result_p2 = Result{3};

inline constexpr auto puzzle_expected_p1 = Result{654};
inline constexpr auto puzzle_expected_p2 = Result{57};
} // namespace tests

} // namespace aoc::y2015::day17
