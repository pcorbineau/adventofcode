#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day11.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

namespace aoc::y2015::day11 {

[[nodiscard]] constexpr auto is_valid(const std::string_view password) -> bool {
    const auto first_pair = static_cast<usize>(
        std::ranges::distance(password.begin(), std::ranges::adjacent_find(password))
    );
    if (first_pair == password.size() or password.find_first_of("iol") != std::string_view::npos) {
        return false;
    }
    const auto letter     = password.at(first_pair);
    const auto rest       = password.substr(first_pair + 2);
    const auto other_pair = std::ranges::distance(
        rest.begin(),
        std::ranges::adjacent_find(rest, [&](const char lhs, const char rhs) {
            return lhs == rhs and lhs != letter;
        })
    );
    return std::cmp_less(other_pair, rest.size())
       and std::ranges::any_of(password | std::views::adjacent<3>, [](const auto triple) {
               const auto [a, b, c] = triple;
               return b == a + 1 and c == b + 1;
           });
}

// Increments like a base-26 number, skipping the forbidden letters
constexpr auto increment(std::string& password) -> void {
    const auto last
        = std::ranges::find_last_if(password, [](const char letter) { return letter != 'z'; });
    std::ranges::fill(last.begin() + 1, password.end(), 'a');
    auto& letter = *last.begin();
    ++letter;
    if (std::string_view{"iol"}.contains(letter)) { ++letter; }
}

[[nodiscard]] constexpr auto next_password(std::string password) -> std::string {
    // Jumps over every password containing the first forbidden letter
    const auto forbidden = password.find_first_of("iol");
    if (forbidden == std::string::npos) {
        increment(password);
    } else {
        ++password.at(forbidden);
        std::ranges::fill(password | std::views::drop(forbidden + 1), 'a');
    }
    repeat_until([&] {
        if (is_valid(password)) { return true; }
        increment(password);
        return false;
    });
    return password;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return next_password(std::string{strip(input)});
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return next_password(part1(input));
}

namespace tests {
inline constexpr auto input              = "ghijklmn";
inline constexpr auto expected_result_p1 = std::string_view{"ghjaabcc"};
inline constexpr auto input_2            = "abcdefgh";
inline constexpr auto expected_result_2  = std::string_view{"abcdffaa"};

inline constexpr auto puzzle_expected_p1 = std::string_view{"hxbxxyzz"};
inline constexpr auto puzzle_expected_p2 = std::string_view{"hxcaabcc"};
} // namespace tests

} // namespace aoc::y2015::day11
