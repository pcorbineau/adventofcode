#pragma once
#include <aoc/permutations.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day09.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day09 {

// Length of every route visiting each city once
[[nodiscard]] constexpr auto route_lengths(const std::string_view input) -> std::vector<Result> {
    const auto roads = lines(input)
                     | std::views::transform([](const std::string_view line) {
                           return split(line, ' ') | std::ranges::to<std::vector>();
                       })
                     | std::ranges::to<std::vector>();
    auto cities = roads
                | std::views::transform([](const auto& words) { return words.at(0); })
                | std::ranges::to<std::vector>();
    std::ranges::copy(
        roads | std::views::transform([](const auto& words) { return words.at(2); }),
        std::back_inserter(cities)
    );
    std::ranges::sort(cities);
    cities.erase(std::ranges::unique(cities).begin(), cities.end());

    const auto count     = cities.size();
    auto       distances = std::vector<Result>(count * count);
    // "London to Dublin = 464"
    std::ranges::for_each(roads, [&](const auto& words) {
        const auto from                   = index_of(cities, words.at(0));
        const auto to                     = index_of(cities, words.at(2));
        const auto dist                   = parse_integer<Result>(words.at(4));
        distances.at((from * count) + to) = dist;
        distances.at((to * count) + from) = dist;
    });

    auto lengths = std::vector<Result>{};
    std::ranges::for_each(
        permutations(std::views::iota(usize{0}, count) | std::ranges::to<std::vector>()),
        [&](const auto& route) {
            lengths.push_back(
                sum(route | std::views::pairwise_transform([&](const usize from, const usize to) {
                        return distances.at((from * count) + to);
                    }))
            );
        }
    );
    return lengths;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::min(route_lengths(input));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::max(route_lengths(input));
}

namespace tests {
inline constexpr auto input              = R"(London to Dublin = 464
London to Belfast = 518
Dublin to Belfast = 141
)";
inline constexpr auto expected_result_p1 = Result{605};
inline constexpr auto expected_result_p2 = Result{982};

inline constexpr auto puzzle_expected_p1 = Result{251};
inline constexpr auto puzzle_expected_p2 = Result{898};
} // namespace tests

} // namespace aoc::y2015::day09
