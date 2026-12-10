#pragma once
#include <aoc/text.hpp>
#include <aoc2020/inputs/day02.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>

namespace aoc::y2020::day02 {

// "low-high letter: password"
struct Policy {
    usize            low;
    usize            high;
    char             letter;
    std::string_view password;
};

// "1-3 a: abcde"
[[nodiscard]] constexpr auto parse_policy(const std::string_view line) -> Policy {
    const auto dash  = line.find('-');
    const auto space = line.find(' ');
    return {
        .low      = parse_integer<usize>(line.substr(0, dash)),
        .high     = parse_integer<usize>(line.substr(dash + 1)),
        .letter   = line.at(space + 1),
        .password = line.substr(space + std::string_view{" a: "}.size()),
    };
}

[[nodiscard]] constexpr auto count_valid(
    const std::string_view input,
    auto                   is_valid
) -> Result {
    return std::ranges::count_if(lines(input) | std::views::transform(parse_policy), is_valid);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_valid(input, [](const Policy& policy) {
        const auto count = static_cast<usize>(std::ranges::count(policy.password, policy.letter));
        return policy.low <= count and count <= policy.high;
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_valid(input, [](const Policy& policy) {
        return (policy.password.at(policy.low - 1) == policy.letter)
            != (policy.password.at(policy.high - 1) == policy.letter);
    });
}

namespace tests {
inline constexpr auto input              = R"(1-3 a: abcde
1-3 b: cdefg
2-9 c: ccccccccc
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{1};

inline constexpr auto puzzle_expected_p1 = Result{645};
inline constexpr auto puzzle_expected_p2 = Result{737};
} // namespace tests

} // namespace aoc::y2020::day02
