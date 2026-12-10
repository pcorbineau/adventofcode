#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day01.hpp>

#include <algorithm>
#include <limits>
#include <numeric>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2018::day01 {

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Result> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               return parse_integer<Result>(line.starts_with('+') ? line.substr(1) : line);
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(parse_input(input));
}

// Frequency reached during the first pass
struct Visit {
    Result residue; // frequency modulo the drift of one pass
    Result frequency;
    Result index;

    constexpr auto operator<=>(const Visit&) const = default;
};

// Repeat of a frequency: when, and which frequency
struct Repeat {
    Result time;
    Result frequency;

    constexpr auto operator<=>(const Repeat&) const = default;
};

// Pass k reaches f_i + k * drift: within a residue class, f_i first repeats the next larger
// frequency of the class (or an equal one, still during the first pass)
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto changes = parse_input(input);
    const auto total   = sum(changes);
    const auto sign    = total < 0 ? Result{-1} : Result{1};
    const auto drift   = total * sign;
    const auto count   = std::ssize(changes);
    auto       sums    = std::vector<Result>(changes.size());
    std::inclusive_scan(changes.begin(), changes.end(), sums.begin());
    auto visits = std::views::iota(Result{0}, count)
                | std::views::transform([&](const Result index) {
                      const auto frequency
                          = index == 0 ? 0 : sums.at(static_cast<usize>(index - 1)) * sign;
                      return Visit{
                          .residue   = drift == 0 ? 0 : ((frequency % drift) + drift) % drift,
                          .frequency = frequency,
                          .index     = index,
                      };
                  })
                | std::ranges::to<std::vector>();
    std::ranges::sort(visits);
    auto repeats
        = visits
        | std::views::pairwise
        | std::views::filter([drift](const auto& pair) {
              const auto& [lower, upper] = pair;
              return lower.residue == upper.residue
                 and (drift != 0 or lower.frequency == upper.frequency);
          })
        | std::views::transform([&](const auto& pair) {
              const auto& [lower, upper] = pair;
              if (lower.frequency == upper.frequency) {
                  return Repeat{.time = upper.index, .frequency = upper.frequency};
              }
              return Repeat{
                  .time      = ((upper.frequency - lower.frequency) / drift * count) + lower.index,
                  .frequency = upper.frequency,
              };
          });
    // Without drift, the second pass starts by repeating 0
    const auto none = drift == 0
                        ? Repeat{.time = count, .frequency = 0}
                        : Repeat{.time = std::numeric_limits<Result>::max(), .frequency = 0};
    return std::ranges::fold_left(
               repeats,
               none,
               [](const Repeat& a, const Repeat& b) -> Repeat { return std::min(a, b); }
           ).frequency
         * sign;
}

namespace tests {
inline constexpr auto input              = "+1\n-2\n+3\n+1\n";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{2};
inline constexpr auto input_zero         = "+1\n-1\n";
inline constexpr auto expected_zero      = Result{0};
inline constexpr auto input_negative     = "-6\n+3\n+8\n+5\n-6\n";
inline constexpr auto expected_negative  = Result{5};
inline constexpr auto input_seven        = "+7\n+7\n-2\n-7\n-4\n";
inline constexpr auto expected_seven     = Result{14};

inline constexpr auto puzzle_expected_p1 = Result{416};
inline constexpr auto puzzle_expected_p2 = Result{56752};
} // namespace tests

} // namespace aoc::y2018::day01
