#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day15.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day15 {

[[nodiscard]] constexpr auto hash(const std::string_view str) -> usize {
    return std::ranges::fold_left(str, usize{0}, [](const usize value, const char c) {
        return ((value + static_cast<usize>(c)) * 17) % 256;
    });
}

struct Lens {
    std::string_view label;
    Result           focal;
};

[[nodiscard]] constexpr auto steps(const std::string_view input) {
    return split(strip(input), ',');
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(steps(input) | std::views::transform(hash));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto boxes = std::array<std::vector<Lens>, 256>{};
    std::ranges::for_each(steps(input), [&](const std::string_view step) {
        const auto operation = step.find_first_of("=-");
        const auto label     = step.substr(0, operation);
        auto&      box       = boxes.at(hash(label));
        const auto lens      = std::ranges::find(box, label, &Lens::label);
        if (step.at(operation) == '-') {
            if (lens != box.end()) { box.erase(lens); }
            return;
        }
        const auto focal = parse_integer<Result>(step.substr(operation + 1));
        if (lens == box.end()) {
            box.push_back({.label = label, .focal = focal});
        } else {
            lens->focal = focal;
        }
    });
    return sum(
        boxes | std::views::enumerate | std::views::transform([](const auto& numbered) {
            const auto& [number, box] = numbered;
            return sum(box | std::views::enumerate | std::views::transform([&](const auto& slot) {
                           const auto& [index, lens] = slot;
                           return (number + 1) * (index + 1) * lens.focal;
                       }));
        })
    );
}

namespace tests {
inline constexpr auto input              = "rn=1,cm-,qp=3,cm=2,qp-,pc=4,ot=9,ab=5,pc-,pc=6,ot=7\n";
inline constexpr auto expected_hash      = usize{52};
inline constexpr auto expected_result_p1 = Result{1320};
inline constexpr auto expected_result_p2 = Result{145};

inline constexpr auto puzzle_expected_p1 = Result{522547};
inline constexpr auto puzzle_expected_p2 = Result{229271};
} // namespace tests

} // namespace aoc::y2023::day15
