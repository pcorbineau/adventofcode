#pragma once
#include <aoc/text.hpp>
#include <aoc2015/inputs/day19.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2015::day19 {

using Replacement = std::pair<std::string_view, std::string_view>;

struct Machine {
    std::vector<Replacement> replacements;
    std::string_view         molecule;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Machine {
    const auto rows = lines(input) | std::ranges::to<std::vector>();
    return {
        .replacements
        = rows
        | std::views::take(rows.size() - 1)
        | std::views::transform([](const std::string_view line) {
              constexpr auto marker = std::string_view{" => "};
              const auto     arrow  = line.find(marker);
              return Replacement{line.substr(0, arrow), line.substr(arrow + marker.size())};
          })
        | std::ranges::to<std::vector>(),
        .molecule = rows.back(),
    };
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto machine   = parse_input(input);
    const auto molecule  = machine.molecule;
    auto       molecules = machine.replacements
                   | std::views::transform([&](const Replacement& replacement) {
                         const auto from = replacement.first;
                         const auto to   = replacement.second;
                         return std::views::iota(usize{0}, molecule.size())
                              | std::views::filter([=](const usize i) {
                                    return molecule.substr(i).starts_with(from);
                                })
                              | std::views::transform([=](const usize i) {
                                    return std::string{molecule.substr(0, i)}
                                         + std::string{to}
                                         + std::string{molecule.substr(i + from.size())};
                                });
                     })
                   | std::views::join
                   | std::ranges::to<std::vector>();
    std::ranges::sort(molecules);
    return std::ranges::distance(molecules.begin(), std::ranges::unique(molecules).begin());
}

// The grammar is X => XX, X => X Rn X Ar, X => X Rn X (Y X)+ Ar from e => XX: each step adds
// one element, plus 2 for Rn/Ar and 2 for each Y X.
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto molecule = parse_input(input).molecule;
    const auto elements
        = std::ranges::count_if(molecule, [](const char c) { return c >= 'A' and c <= 'Z'; });
    const auto count = [&](const std::string_view element) {
        return std::ranges::distance(
            molecule
            | std::views::slide(element.size())
            | std::views::filter([&](const auto window) {
                  return std::ranges::equal(window, element);
              })
        );
    };
    return elements - count("Rn") - count("Ar") - (2 * count("Y")) - 1;
}

namespace tests {
inline constexpr auto input              = R"(H => HO
H => OH
O => HH

HOHOHO
)";
inline constexpr auto expected_result_p1 = Result{7};
// The puzzle example does not follow the grammar of real inputs: one that does
inline constexpr auto input_p2           = R"(e => HF
H => CRnFAr
H => CRnFYFAr

CRnFYFArF
)";
inline constexpr auto expected_result_p2 = Result{2};

inline constexpr auto puzzle_expected_p1 = Result{576};
inline constexpr auto puzzle_expected_p2 = Result{207};
} // namespace tests

} // namespace aoc::y2015::day19
