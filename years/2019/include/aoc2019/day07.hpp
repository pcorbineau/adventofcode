#pragma once
#include <aoc/iterate.hpp>
#include <aoc/permutations.hpp>
#include <aoc2019/inputs/day07.hpp>
#include <aoc2019/intcode.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2019::day07 {

// Thruster signal of the amplifiers wired in a loop until one halts
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto signal(
    const std::vector<i64>& program,
    const std::vector<i64>& phases
) -> Result {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    auto amplifiers = phases
                    | std::views::transform([&](const i64 phase) {
                          auto amplifier = Intcode{program};
                          amplifier.push(phase);
                          return amplifier;
                      })
                    | std::ranges::to<std::vector>();
    auto value = Result{0};
    repeat_until([&] {
        return not std::ranges::all_of(amplifiers, [&](Intcode& amplifier) {
            amplifier.push(value);
            if (amplifier.run() != Intcode::State::output) { return false; }
            value = amplifier.output();
            return true;
        });
    });
    return value;
}

[[nodiscard]] constexpr auto max_signal(
    const std::string_view  input,
    const std::vector<i64>& phases
) -> Result {
    const auto program = parse_program(input);
    return std::ranges::max(permutations(phases) | std::views::transform([&](const auto& order) {
                                return signal(program, order);
                            }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return max_signal(input, {0, 1, 2, 3, 4});
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return max_signal(input, {5, 6, 7, 8, 9});
}

namespace tests {
inline constexpr auto input_p1 = "3,15,3,16,1002,16,10,16,1,16,15,15,4,15,99,0,0";
inline constexpr auto input_p2
    = "3,26,1001,26,-4,26,3,27,1002,27,2,27,1,27,26,27,4,27,1001,28,-1,28,1005,28,6,99,0,0,5";
inline constexpr auto expected_result_p1 = Result{43210};
inline constexpr auto expected_result_p2 = Result{139629729};

inline constexpr auto puzzle_expected_p1 = Result{366376};
inline constexpr auto puzzle_expected_p2 = Result{21596786};
} // namespace tests

} // namespace aoc::y2019::day07
