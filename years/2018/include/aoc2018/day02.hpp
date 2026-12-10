#pragma once
#include <aoc/text.hpp>
#include <aoc2018/inputs/day02.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2018::day02 {

// Whether some letter of `id` appears exactly `times` times
[[nodiscard]] constexpr auto has_letter_times(
    const std::string_view id,
    const isize            times
) -> bool {
    return std::ranges::any_of(id, [&](const char letter) {
        return std::ranges::count(id, letter) == times;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto ids = lines(input) | std::ranges::to<std::vector>();
    return std::ranges::count_if(ids, [](const auto id) { return has_letter_times(id, 2); })
         * std::ranges::count_if(ids, [](const auto id) { return has_letter_times(id, 3); });
}

[[nodiscard]] constexpr auto common_letters(
    const std::string_view lhs,
    const std::string_view rhs
) -> std::string {
    return std::views::zip(lhs, rhs)
         | std::views::filter([](const auto& pair) {
               return std::get<0>(pair) == std::get<1>(pair);
           })
         | std::views::elements<0>
         | std::ranges::to<std::string>();
}

// Letters shared by the two ids differing by exactly one letter
[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    const auto ids     = lines(input) | std::ranges::to<std::vector>();
    auto       commons = std::views::cartesian_product(ids, ids)
                 | std::views::transform([](const auto& pair) {
                       return common_letters(std::get<0>(pair), std::get<1>(pair));
                   })
                 | std::views::filter([&](const std::string& common) {
                       return common.size() + 1 == ids.front().size();
                   });
    return *std::ranges::begin(commons);
}

namespace tests {
inline constexpr auto input_p1           = R"(abcdef
bababc
abbcde
abcccd
aabcdd
abcdee
ababab
)";
inline constexpr auto input_p2           = R"(abcde
fghij
klmno
pqrst
fguij
axcye
wvxyz
)";
inline constexpr auto expected_result_p1 = Result{12};
inline constexpr auto expected_result_p2 = std::string_view{"fgij"};

inline constexpr auto puzzle_expected_p1 = Result{6448};
inline constexpr auto puzzle_expected_p2 = std::string_view{"evsialkqyiurohzpwucngttmf"};
} // namespace tests

} // namespace aoc::y2018::day02
