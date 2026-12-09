#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2017/inputs/day13.hpp>

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day13 {

struct Layer {
    Result depth;
    Result range;

    // Steps for the scanner to come back to the top
    [[nodiscard]] constexpr auto period() const -> Result { return 2 * (range - 1); }

    [[nodiscard]] constexpr auto catches(const Result delay) const -> bool {
        return (depth + delay) % period() == 0;
    }
};

// Sorted by period, so that the most often closed layers fail first
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Layer> {
    auto layers = lines(input)
                | std::views::transform([](const std::string_view line) {
                      const auto values = integers<Result>(line);
                      return Layer{.depth = values.at(0), .range = values.at(1)};
                  })
                | std::ranges::to<std::vector>();
    std::ranges::sort(layers, {}, &Layer::period);
    return layers;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(
        parse_input(input)
        | std::views::filter([](const Layer& layer) { return layer.catches(0); })
        | std::views::transform([](const Layer& layer) { return layer.depth * layer.range; })
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto max_sieve = Result{100'000};
    const auto     layers    = parse_input(input);
    const auto     safe      = [](const auto& checked, const Result delay) {
        return std::ranges::none_of(checked, [delay](const Layer& layer) {
            return layer.catches(delay);
        });
    };

    // Delays modulo `sieve` that the shortest-period layers let through
    const auto sieve = std::ranges::fold_left(
        layers | std::views::transform(&Layer::period),
        Result{1},
        [](const Result modulus, const Result period) {
            const auto next = std::lcm(modulus, period);
            return next > max_sieve ? modulus : next;
        }
    );
    const auto sieved
        = layers
        | std::views::filter([sieve](const Layer& layer) { return sieve % layer.period() == 0; })
        | std::ranges::to<std::vector>();
    const auto residues
        = std::views::iota(Result{0}, sieve)
        | std::views::filter([&](const Result delay) { return safe(sieved, delay); })
        | std::ranges::to<std::vector>();

    auto delays = std::views::iota(Result{0})
                | std::views::transform([&](const Result round) {
                      return residues | std::views::transform([round, sieve](const Result residue) {
                                 return (round * sieve) + residue;
                             });
                  })
                | std::views::join;
    return *std::ranges::find_if(delays, [&](const Result delay) { return safe(layers, delay); });
}

namespace tests {
inline constexpr auto input              = "0: 3\n"
                                           "1: 2\n"
                                           "4: 4\n"
                                           "6: 4\n";
inline constexpr auto expected_result_p1 = Result{24};
inline constexpr auto expected_result_p2 = Result{10};

inline constexpr auto puzzle_expected_p1 = Result{748};
inline constexpr auto puzzle_expected_p2 = Result{3873662};
} // namespace tests

} // namespace aoc::y2017::day13
