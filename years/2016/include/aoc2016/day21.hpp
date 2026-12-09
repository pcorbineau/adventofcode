#pragma once
#include <aoc/core.hpp>
#include <aoc2016/inputs/day21.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2016::day21 {

[[nodiscard]] constexpr auto rotate_right(
    std::string text,
    const usize steps
) -> std::string {
    std::ranges::rotate(text, text.end() - static_cast<isize>(steps % text.size()));
    return text;
}

[[nodiscard]] constexpr auto rotate_left(
    std::string text,
    const usize steps
) -> std::string {
    std::ranges::rotate(text, text.begin() + static_cast<isize>(steps % text.size()));
    return text;
}

[[nodiscard]] constexpr auto rotate_on_letter(
    const std::string& text,
    const char         letter
) -> std::string {
    const auto index = text.find(letter);
    return rotate_right(text, 1 + index + (index >= 4 ? 1 : 0));
}

[[nodiscard]] constexpr auto move(
    std::string text,
    const usize from,
    const usize to
) -> std::string {
    const auto letter = text.at(from);
    text.erase(from, 1);
    text.insert(to, 1, letter);
    return text;
}

// Applies one operation, or undoes it when `inverse`
[[nodiscard]] constexpr auto apply(
    std::string            text,
    const std::string_view operation,
    const bool             inverse
) -> std::string {
    const auto words  = split(operation, ' ') | std::ranges::to<std::vector>();
    const auto number = [&](const usize word) { return parse_integer<usize>(words.at(word)); };
    if (operation.starts_with("swap position")) {
        std::swap(text.at(number(2)), text.at(number(5)));
    } else if (operation.starts_with("swap letter")) {
        std::ranges::replace(text, words[2][0], '_');
        std::ranges::replace(text, words[5][0], words[2][0]);
        std::ranges::replace(text, '_', words[5][0]);
    } else if (operation.starts_with("rotate based")) {
        if (not inverse) { return rotate_on_letter(text, words[6][0]); }
        // Not always unique for short texts: the first candidate wins
        const auto candidates
            = std::views::iota(usize{0}, text.size())
            | std::views::transform([&](const usize steps) { return rotate_left(text, steps); });
        return *std::ranges::find_if(candidates, [&](const std::string& before) {
            return rotate_on_letter(before, words[6][0]) == text;
        });
    } else if (operation.starts_with("rotate")) {
        return (words[1] == "left") != inverse ? rotate_left(text, number(2))
                                               : rotate_right(text, number(2));
    } else if (operation.starts_with("reverse")) {
        std::ranges::reverse(
            text.begin() + static_cast<isize>(number(2)),
            text.begin() + static_cast<isize>(number(4) + 1)
        );
    } else {
        return inverse ? move(text, number(5), number(2)) : move(text, number(2), number(5));
    }
    return text;
}

[[nodiscard]] constexpr auto scramble(
    const std::string_view input,
    const std::string_view password
) -> std::string {
    return std::ranges::fold_left(
        lines(input),
        std::string{password},
        [](std::string text, const std::string_view operation) {
            return apply(std::move(text), operation, false);
        }
    );
}

[[nodiscard]] constexpr auto unscramble(
    const std::string_view input,
    const std::string_view scrambled
) -> std::string {
    return std::ranges::fold_left(
        lines(input) | std::ranges::to<std::vector>() | std::views::reverse,
        std::string{scrambled},
        [](std::string text, const std::string_view operation) {
            return apply(std::move(text), operation, true);
        }
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return scramble(input, "abcdefgh");
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return unscramble(input, "fbgdceah");
}

namespace tests {
inline constexpr auto input     = R"(swap position 4 with position 0
swap letter d with letter b
reverse positions 0 through 4
rotate left 1 step
move position 1 to position 4
move position 3 to position 0
rotate based on position of letter b
rotate based on position of letter d
)";
inline constexpr auto password  = std::string_view{"abcde"};
inline constexpr auto scrambled = std::string_view{"decab"};

inline constexpr auto puzzle_expected_p1 = std::string_view{"ghfacdbe"};
inline constexpr auto puzzle_expected_p2 = std::string_view{"fhgcdaeb"};
} // namespace tests

} // namespace aoc::y2016::day21
