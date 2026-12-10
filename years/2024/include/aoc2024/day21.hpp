#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day21.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2024::day21 {

inline constexpr auto keys = usize{128};

// Rows of keys, ' ' is the gap
inline constexpr auto numeric     = std::string_view{"789456123 0A"};
inline constexpr auto directional = std::string_view{" ^A<v>"};

// costs[from * keys + to]: presses by the human to move from `from` to `to` and press it
using Costs = std::vector<Result>;

[[nodiscard]] constexpr auto sequence_cost(
    const Costs&           costs,
    const std::string_view sequence
) -> Result {
    const auto previous = 'A' + std::string{sequence};
    return sum(
        std::views::zip_transform(
            [&](const char from, const char to) {
                return costs.at((static_cast<usize>(from) * keys) + static_cast<usize>(to));
            },
            previous,
            sequence
        )
    );
}

// Costs on `pad`, operated through a directional keypad of costs `lower`
[[nodiscard]] constexpr auto pad_costs(
    const std::string_view pad,
    const Costs&           lower
) -> Costs {
    auto       costs       = Costs(keys * keys);
    const auto keys_on_pad = pad
                           | std::views::filter([](const char key) { return key != ' '; })
                           | std::ranges::to<std::string>();
    std::ranges::for_each(
        std::views::cartesian_product(keys_on_pad, keys_on_pad),
        [&](const auto& pair) {
            const auto [from, to] = pair;
            const auto a          = static_cast<isize>(pad.find(from));
            const auto b          = static_cast<isize>(pad.find(to));
            const auto ax         = a % 3;
            const auto ay         = a / 3;
            const auto bx         = b % 3;
            const auto by         = b / 3;
            const auto horizontal
                = std::string(static_cast<usize>(ax < bx ? bx - ax : ax - bx), ax < bx ? '>' : '<');
            const auto vertical
                = std::string(static_cast<usize>(ay < by ? by - ay : ay - by), ay < by ? 'v' : '^');
            const auto gap      = static_cast<isize>(pad.find(' '));
            auto       best     = Result{-1};
            const auto consider = [&](const std::string& moves) {
                const auto cost = sequence_cost(lower, moves + 'A');
                if (best < 0 or cost < best) { best = cost; }
            };
            if ((ay * 3) + bx != gap) { consider(horizontal + vertical); }
            if ((by * 3) + ax != gap) { consider(vertical + horizontal); }
            costs.at((static_cast<usize>(from) * keys) + static_cast<usize>(to)) = best;
        }
    );
    return costs;
}

[[nodiscard]] constexpr auto complexity(
    const std::string_view input,
    const usize            robots
) -> Result {
    auto costs = Costs(keys * keys, 1);
    std::ranges::for_each(std::views::iota(usize{0}, robots), [&](usize) {
        costs = pad_costs(directional, costs);
    });
    costs = pad_costs(numeric, costs);
    return sum(lines(input) | std::views::transform([&](const std::string_view code) {
                   return sequence_cost(costs, code) * parse_integer<Result>(code);
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return complexity(input, 2);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return complexity(input, 25);
}

namespace tests {
inline constexpr auto input              = R"(029A
980A
179A
456A
379A
)";
inline constexpr auto expected_result_p1 = Result{126384};
// Not given by the puzzle
inline constexpr auto expected_result_p2 = Result{154115708116294};

inline constexpr auto puzzle_expected_p1 = Result{242484};
inline constexpr auto puzzle_expected_p2 = Result{294209504640384};
} // namespace tests

} // namespace aoc::y2024::day21
