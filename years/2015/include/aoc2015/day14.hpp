#pragma once
#include <aoc/text.hpp>
#include <aoc2015/inputs/day14.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day14 {

inline constexpr Result race_duration = 2503;

struct Reindeer {
    Result speed;
    Result fly;
    Result rest;

    [[nodiscard]] constexpr auto distance(const Result seconds) const noexcept -> Result {
        const auto cycle = fly + rest;
        return speed * (((seconds / cycle) * fly) + std::min(seconds % cycle, fly));
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Reindeer> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               // "Comet can fly 14 km/s for 10 seconds, but then must rest for 127 seconds."
               const auto words = split(line, ' ') | std::ranges::to<std::vector>();
               return Reindeer{
                   .speed = parse_integer<Result>(words.at(3)),
                   .fly   = parse_integer<Result>(words.at(6)),
                   .rest  = parse_integer<Result>(words.at(13)),
               };
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto winning_distance(
    const std::string_view input,
    const Result           seconds
) -> Result {
    return std::ranges::max(
        parse_input(input) | std::views::transform([&](const Reindeer& reindeer) {
            return reindeer.distance(seconds);
        })
    );
}

// Each second, every leading reindeer scores a point
[[nodiscard]] constexpr auto winning_points(
    const std::string_view input,
    const Result           seconds
) -> Result {
    const auto herd   = parse_input(input);
    auto       points = std::vector<Result>(herd.size());
    std::ranges::for_each(std::views::iota(Result{1}, seconds + 1), [&](const Result second) {
        const auto distances = herd
                             | std::views::transform([&](const Reindeer& reindeer) {
                                   return reindeer.distance(second);
                               })
                             | std::ranges::to<std::vector>();
        const auto lead = std::ranges::max(distances);
        std::ranges::for_each(std::views::zip(points, distances), [&](const auto pair) {
            auto [score, distance]  = pair;
            score                  += Result{distance == lead};
        });
    });
    return std::ranges::max(points);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return winning_distance(input, race_duration);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return winning_points(input, race_duration);
}

namespace tests {
inline constexpr auto input
    = R"(Comet can fly 14 km/s for 10 seconds, but then must rest for 127 seconds.
Dancer can fly 16 km/s for 11 seconds, but then must rest for 162 seconds.
)";
inline constexpr auto seconds            = Result{1000};
inline constexpr auto expected_result_p1 = Result{1120};
inline constexpr auto expected_result_p2 = Result{689};

inline constexpr auto puzzle_expected_p1 = Result{2696};
inline constexpr auto puzzle_expected_p2 = Result{1084};
} // namespace tests

} // namespace aoc::y2015::day14
