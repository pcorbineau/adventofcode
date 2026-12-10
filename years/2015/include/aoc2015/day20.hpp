#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day20.hpp>

#include <algorithm>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day20 {

// Offset of the first house of a window of present counts reaching `target`
[[nodiscard]] constexpr auto first_in_window(
    const std::vector<Result>& presents,
    const Result               target
) -> std::optional<Result> {
    const auto found
        = std::ranges::find_if(presents, [&](const Result count) { return count >= target; });
    if (found == presents.end()) { return std::nullopt; }
    return std::ranges::distance(presents.begin(), found);
}

// Lowest house getting at least `target` presents, `fill(presents, from)` counting the presents
// of the houses of a window: windows avoid sieving far beyond the answer.
[[nodiscard]] constexpr auto lowest_house(
    const Result target,
    auto         fill
) -> Result {
    const auto window = std::clamp(target / 64, Result{64}, Result{32768});
    auto       from   = Result{1};
    auto       house  = std::optional<Result>{};
    repeat_until([&] {
        auto presents = std::vector<Result>(static_cast<usize>(window));
        fill(presents, from);
        house  = first_in_window(presents, target).transform([&](const Result offset) {
            return from + offset;
        });
        from  += window;
        return house.has_value();
    });
    return house.value_or(0);
}

// Multiples of `step` among the houses of a window
[[nodiscard]] constexpr auto multiples_in_window(
    const std::vector<Result>& presents,
    const Result               from,
    const Result               step
) {
    const auto first = ((from + step - 1) / step) * step;
    return std::views::iota(first, std::max(first, from + std::ssize(presents)))
         | std::views::stride(step);
}

// Elf d visits every multiple of d: pairs divisors d <= sqrt(n) with n / d
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return lowest_house(
        parse_integer<Result>(strip(input)),
        [](std::vector<Result>& presents, const Result from) {
            const auto last = from + std::ssize(presents) - 1;
            std::ranges::for_each(
                std::views::iota(Result{1})
                    | std::views::take_while([&](const Result d) { return d * d <= last; }),
                [&](const Result d) {
                    std::ranges::for_each(
                        multiples_in_window(presents, from, d),
                        [&](const Result house) {
                            const auto pair = house / d;
                            if (d > pair) { return; }
                            presents.at(static_cast<usize>(house - from))
                                += 10 * (d == pair ? d : d + pair);
                        }
                    );
                }
            );
        }
    );
}

// Elf d visits houses d * k, k <= 50
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return lowest_house(
        parse_integer<Result>(strip(input)),
        [](std::vector<Result>& presents, const Result from) {
            std::ranges::for_each(std::views::iota(Result{1}, Result{51}), [&](const Result k) {
                std::ranges::for_each(
                    multiples_in_window(presents, from, k),
                    [&](const Result house) {
                        presents.at(static_cast<usize>(house - from)) += 11 * (house / k);
                    }
                );
            });
        }
    );
}

namespace tests {
inline constexpr auto input              = "130";
inline constexpr auto expected_result_p1 = Result{8};
inline constexpr auto expected_result_p2 = Result{6};

inline constexpr auto puzzle_expected_p1 = Result{776160};
inline constexpr auto puzzle_expected_p2 = Result{786240};
} // namespace tests

} // namespace aoc::y2015::day20
