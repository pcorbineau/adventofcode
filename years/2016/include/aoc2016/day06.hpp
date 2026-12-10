#pragma once
#include <aoc/text.hpp>
#include <aoc2016/inputs/day06.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2016::day06 {

// Per column, the letter whose count is best according to `compare`
template <typename Compare>
[[nodiscard]] constexpr auto corrected(
    const std::string_view input,
    const Compare          compare
) -> std::string {
    const auto messages = lines(input) | std::ranges::to<std::vector>();
    return std::views::iota(usize{0}, messages.front().size())
         | std::views::transform([&](const usize column) {
               const auto count = [&](const char letter) {
                   return std::ranges::count(
                       messages,
                       letter,
                       [column](const std::string_view message) { return message.at(column); }
                   );
               };
               return std::ranges::min(
                   std::views::iota('a', static_cast<char>('z' + 1))
                       | std::views::filter([&](const char letter) { return count(letter) > 0; }),
                   compare,
                   count
               );
           })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return corrected(input, std::ranges::greater{});
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return corrected(input, std::ranges::less{});
}

namespace tests {
inline constexpr auto input              = R"(eedadn
drvtee
eandsr
raavrd
atevrs
tsrnev
sdttsa
rasrtv
nssdts
ntnada
svetve
tesnvt
vntsnd
vrdear
dvrsen
enarar
)";
inline constexpr auto expected_result_p1 = std::string_view{"easter"};
inline constexpr auto expected_result_p2 = std::string_view{"advent"};

inline constexpr auto puzzle_expected_p1 = std::string_view{"zcreqgiv"};
inline constexpr auto puzzle_expected_p2 = std::string_view{"pljvorrk"};
} // namespace tests

} // namespace aoc::y2016::day06
