#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2017/inputs/day20.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day20 {

using Vector = std::array<Result, 3>;

struct Particle {
    Vector position;
    Vector velocity;
    Vector acceleration;

    // Position after `time` ticks (velocity is updated before position)
    [[nodiscard]] constexpr auto at(const Result time) const -> Vector {
        auto result = Vector{};
        std::ranges::transform(
            std::views::iota(usize{0}, usize{3}),
            result.begin(),
            [&](const usize axis) {
                return position.at(axis)
                     + (velocity.at(axis) * time)
                     + (acceleration.at(axis) * time * (time + 1) / 2);
            }
        );
        return result;
    }
};

// "p=<x,y,z>, v=<x,y,z>, a=<x,y,z>"
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Particle> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto v = integers<Result>(line);
               return Particle{
                   .position     = {v.at(0), v.at(1), v.at(2)},
                   .velocity     = {v.at(3), v.at(4), v.at(5)},
                   .acceleration = {v.at(6), v.at(7), v.at(8)},
               };
           })
         | std::ranges::to<std::vector>();
}

// The closest one in the long run, observed far in the future
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    constexpr auto far       = Result{100'000};
    const auto     distances = parse_input(input)
                         | std::views::transform([](const Particle& p) {
                               return sum(p.at(far) | std::views::transform([](const Result c) {
                                              return std::max(c, -c);
                                          }));
                           })
                         | std::ranges::to<std::vector>();
    return std::ranges::min_element(distances) - distances.begin();
}

// Simulates long enough for every collision to happen
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto ticks     = Result{100};
    auto           particles = parse_input(input);
    std::ranges::for_each(std::views::iota(Result{1}, ticks), [&](const Result time) {
        auto positions = particles
                       | std::views::transform([time](const Particle& p) { return p.at(time); })
                       | std::ranges::to<std::vector>();
        std::ranges::sort(positions);
        std::erase_if(particles, [&](const Particle& particle) {
            const auto [first, last] = std::ranges::equal_range(positions, particle.at(time));
            return last - first > 1;
        });
    });
    return std::ssize(particles);
}

namespace tests {
inline constexpr auto input_p1           = "p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>\n"
                                           "p=< 4,0,0>, v=< 0,0,0>, a=<-2,0,0>\n";
inline constexpr auto expected_result_p1 = Result{0};
inline constexpr auto input_p2           = "p=<-6,0,0>, v=< 3,0,0>, a=< 0,0,0>\n"
                                           "p=<-4,0,0>, v=< 2,0,0>, a=< 0,0,0>\n"
                                           "p=<-2,0,0>, v=< 1,0,0>, a=< 0,0,0>\n"
                                           "p=< 3,0,0>, v=<-1,0,0>, a=< 0,0,0>\n";
inline constexpr auto expected_result_p2 = Result{1};

inline constexpr auto puzzle_expected_p1 = Result{144};
inline constexpr auto puzzle_expected_p2 = Result{477};
} // namespace tests

} // namespace aoc::y2017::day20
