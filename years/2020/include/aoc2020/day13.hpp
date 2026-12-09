#pragma once
#include <aoc/core.hpp>
#include <aoc2020/inputs/day13.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2020::day13 {

struct Bus {
    Result offset; // position in the list
    Result id;
};

[[nodiscard]] constexpr auto parse_buses(const std::string_view input) -> std::vector<Bus> {
    const auto schedule = *std::ranges::next(lines(input).begin());
    return std::views::split(schedule, ',')
         | to_string_view
         | std::views::enumerate
         | std::views::filter([](const auto& entry) { return std::get<1>(entry) != "x"; })
         | std::views::transform([](const auto& entry) {
               const auto [offset, id] = entry;
               return Bus{.offset = static_cast<Result>(offset), .id = parse_integer<Result>(id)};
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto earliest = parse_integer<Result>(input);
    const auto wait     = [&](const Bus& bus) { return (bus.id - (earliest % bus.id)) % bus.id; };
    const auto bus      = std::ranges::min(parse_buses(input), {}, wait);
    return bus.id * wait(bus);
}

struct Sieve {
    Result time;
    Result step;
};

// Chinese remainder theorem by sieving: the ids are pairwise coprime
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::fold_left(
               parse_buses(input),
               Sieve{.time = 0, .step = 1},
               [](const Sieve sieve, const Bus& bus) {
                   auto times = std::views::iota(Result{0}, bus.id)
                              | std::views::transform([&](const Result k) {
                                    return sieve.time + (k * sieve.step);
                                });
                   return Sieve{
                       .time = *std::ranges::find_if(
                           times,
                           [&](const Result time) { return (time + bus.offset) % bus.id == 0; }
                       ),
                       .step = sieve.step * bus.id,
                   };
               }
    ).time;
}

namespace tests {
inline constexpr auto input              = R"(939
7,13,x,x,59,x,31,19
)";
inline constexpr auto expected_result_p1 = Result{295};
inline constexpr auto expected_result_p2 = Result{1068781};

inline constexpr auto puzzle_expected_p1 = Result{115};
inline constexpr auto puzzle_expected_p2 = Result{756261495958122};
} // namespace tests

} // namespace aoc::y2020::day13
