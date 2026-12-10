#pragma once
#include <aoc/text.hpp>
#include <aoc2025/inputs/day01.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2025::day01 {

inline constexpr Result dial_size = 100;
inline constexpr Result start     = 50;

// Right rotations are positive, left ones negative
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Result> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto clicks = parse_integer<Result>(line.substr(1));
               return line.front() == 'L' ? -clicks : clicks;
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto turned(
    const Result position,
    const Result rotation
) noexcept -> Result {
    return (((position + rotation) % dial_size) + dial_size) % dial_size;
}

struct Dial {
    Result position;
    Result zeros;
};

// Applies every rotation, `zeros(position, rotation)` counting the zeros it hits
[[nodiscard]] constexpr auto count_zeros(
    const std::string_view input,
    auto                   zeros
) -> Result {
    return std::ranges::fold_left(
               parse_input(input),
               Dial{.position = start, .zeros = 0},
               [&](const Dial dial, const Result rotation) {
                   return Dial{
                       .position = turned(dial.position, rotation),
                       .zeros    = dial.zeros + zeros(dial.position, rotation),
                   };
               }
    ).zeros;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_zeros(input, [](const Result position, const Result rotation) {
        return Result{turned(position, rotation) == 0};
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_zeros(input, [](const Result position, const Result rotation) {
        // Turning left from `position` is turning right from its mirror
        const auto from = rotation < 0 ? (dial_size - position) % dial_size : position;
        return (from + (rotation < 0 ? -rotation : rotation)) / dial_size;
    });
}

namespace tests {
inline constexpr auto input = R"(L68
L30
R48
L5
R60
L55
L1
L99
R14
L82
)";
inline constexpr auto expected_parsed
    = std::array<Result, 10>{-68, -30, 48, -5, 60, -55, -1, -99, 14, -82};
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{6};

inline constexpr auto puzzle_expected_p1 = Result{989};
inline constexpr auto puzzle_expected_p2 = Result{5941};
} // namespace tests

} // namespace aoc::y2025::day01
