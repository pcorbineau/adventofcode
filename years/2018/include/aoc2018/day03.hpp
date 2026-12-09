#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2018/inputs/day03.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2018::day03 {

struct Claim {
    Result id;
    isize  left;
    isize  top;
    isize  width;
    isize  height;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Claim> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto values = integers<isize>(line);
               return Claim{
                   .id     = values.at(0),
                   .left   = values.at(1),
                   .top    = values.at(2),
                   .width  = values.at(3),
                   .height = values.at(4),
               };
           })
         | std::ranges::to<std::vector>();
}

// Number of claims covering each square inch, row-major
struct Fabric {
    isize              width;
    std::vector<isize> claims;

    [[nodiscard]] constexpr auto cells(const Claim& claim) const {
        return std::views::cartesian_product(
                   std::views::iota(claim.top, claim.top + claim.height),
                   std::views::iota(claim.left, claim.left + claim.width)
               )
             | std::views::transform([this](const auto& cell) {
                   return static_cast<usize>((std::get<0>(cell) * width) + std::get<1>(cell));
               });
    }
};

[[nodiscard]] constexpr auto cut(const std::vector<Claim>& claims) -> Fabric {
    const auto width  = std::ranges::max(claims | std::views::transform([](const Claim& claim) {
                                            return claim.left + claim.width;
                                        }));
    const auto height = std::ranges::max(claims | std::views::transform([](const Claim& claim) {
                                             return claim.top + claim.height;
                                         }));
    auto       fabric
        = Fabric{.width = width, .claims = std::vector<isize>(static_cast<usize>(width * height))};
    std::ranges::for_each(claims, [&](const Claim& claim) {
        std::ranges::for_each(fabric.cells(claim), [&](const usize cell) {
            ++fabric.claims.at(cell);
        });
    });
    return fabric;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::count_if(cut(parse_input(input)).claims, [](const isize count) {
        return count > 1;
    });
}

// Id of the only claim overlapping no other
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto claims = parse_input(input);
    const auto fabric = cut(claims);
    return std::ranges::find_if(
               claims,
               [&](const Claim& claim) {
                   return std::ranges::all_of(fabric.cells(claim), [&](const usize cell) {
                       return fabric.claims.at(cell) == 1;
                   });
               }
    )->id;
}

namespace tests {
inline constexpr auto input              = R"(#1 @ 1,3: 4x4
#2 @ 3,1: 4x4
#3 @ 5,5: 2x2
)";
inline constexpr auto expected_result_p1 = Result{4};
inline constexpr auto expected_result_p2 = Result{3};

inline constexpr auto puzzle_expected_p1 = Result{118858};
inline constexpr auto puzzle_expected_p2 = Result{1100};
} // namespace tests

} // namespace aoc::y2018::day03
