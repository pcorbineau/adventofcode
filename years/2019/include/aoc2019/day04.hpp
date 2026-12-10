#pragma once
#include <aoc/text.hpp>
#include <aoc2019/inputs/day04.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2019::day04 {

// NOLINTBEGIN(misc-no-recursion)
// Appends every non-decreasing number of `length` digits extending `prefix`
constexpr auto non_decreasing(
    const std::string&        prefix,
    const usize               length,
    std::vector<std::string>& numbers
) -> void {
    if (prefix.size() == length) {
        numbers.push_back(prefix);
        return;
    }
    const auto first = prefix.empty() ? '1' : prefix.back();
    std::ranges::for_each(std::views::iota(first, char{'9' + 1}), [&](const char digit) {
        non_decreasing(prefix + digit, length, numbers);
    });
}
// NOLINTEND(misc-no-recursion)

// Counts the non-decreasing passwords in range whose run lengths are `valid`
template <typename Valid>
[[nodiscard]] constexpr auto count_passwords(
    const std::string_view input,
    Valid                  valid
) -> Result {
    const auto bounds  = split(strip(input), '-') | std::ranges::to<std::vector<std::string>>();
    auto       numbers = std::vector<std::string>{};
    non_decreasing("", bounds.front().size(), numbers);
    return std::ranges::count_if(numbers, [&](const std::string& number) {
        return number >= bounds.front()
           and number <= bounds.back()
           and valid(
                   number
                   | std::views::chunk_by(std::equal_to{})
                   | std::views::transform([](const auto& run) { return std::ranges::ssize(run); })
                   | std::ranges::to<std::vector<Result>>()
           );
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_passwords(input, [](const std::vector<Result>& lengths) {
        return std::ranges::any_of(lengths, [](const Result length) { return length >= 2; });
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_passwords(input, [](const std::vector<Result>& lengths) {
        return std::ranges::contains(lengths, 2);
    });
}

namespace tests {
inline constexpr auto input              = "111-122";
inline constexpr auto expected_result_p1 = Result{10};
inline constexpr auto expected_result_p2 = Result{9};

inline constexpr auto puzzle_expected_p1 = Result{466};
inline constexpr auto puzzle_expected_p2 = Result{292};
} // namespace tests

} // namespace aoc::y2019::day04
