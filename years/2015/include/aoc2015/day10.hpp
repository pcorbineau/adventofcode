#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day10.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>

namespace aoc::y2015::day10 {

// Next term ("1211" -> "111221"). std::string members do the scanning: they stay fast in
// unoptimised builds.
[[nodiscard]] constexpr auto look_and_say(const std::string& digits) -> std::string {
    auto said = std::string{};
    said.reserve(digits.size() * 2);
    auto start = usize{0};
    repeat_until([&] {
        const auto end = std::min(digits.find_first_not_of(digits.at(start), start), digits.size());
        said.push_back(static_cast<char>('0' + (end - start)));
        said.push_back(digits.at(start));
        start = end;
        return start == digits.size();
    });
    return said;
}

// Length of the sequence after `rounds` look-and-say rounds
[[nodiscard]] constexpr auto length_after(
    const std::string_view input,
    const usize            rounds
) -> Result {
    auto digits = std::string{strip(input)};
    std::ranges::for_each(std::views::iota(usize{0}, rounds), [&](usize) {
        digits = look_and_say(digits);
    });
    return std::ssize(digits);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return length_after(input, 40);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return length_after(input, 50);
}

namespace tests {
inline constexpr auto input            = "1";
inline constexpr auto expected_after_5 = Result{6}; // 312211

inline constexpr auto puzzle_expected_p1 = Result{360154};
inline constexpr auto puzzle_expected_p2 = Result{5103798};
} // namespace tests

} // namespace aoc::y2015::day10
