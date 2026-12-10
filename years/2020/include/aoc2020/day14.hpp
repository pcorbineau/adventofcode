#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day14.hpp>

#include <algorithm>
#include <bit>
#include <functional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2020::day14 {

struct Mask {
    u64 ones;
    u64 floating; // X bits
};

[[nodiscard]] constexpr auto parse_mask(const std::string_view bits) -> Mask {
    return std::ranges::fold_left(
        bits,
        Mask{.ones = 0, .floating = 0},
        [](const Mask mask, const char bit) {
            return Mask{
                .ones     = (mask.ones << 1U) | u64{bit == '1'},
                .floating = (mask.floating << 1U) | u64{bit == 'X'},
            };
        }
    );
}

using Write = std::pair<u64, u64>; // address, value

struct Program {
    Mask               mask;
    std::vector<Write> writes;
};

// Runs the program, `decode(mask, address, value)` giving the writes of a mem line
[[nodiscard]] constexpr auto
run(const std::string_view input,
    auto                   decode) -> Result {
    const auto writes = std::ranges::fold_left(
                            lines(input),
                            Program{.mask = {.ones = 0, .floating = 0}, .writes = {}},
                            [&](Program program, const std::string_view line) {
                                const auto value = line.substr(line.find(" = ") + 3);
                                if (line.starts_with("mask")) {
                                    program.mask = parse_mask(value);
                                } else {
                                    program.writes.append_range(decode(
                                        program.mask,
                                        parse_integer<u64>(line.substr(4)),
                                        parse_integer<u64>(value)
                                    ));
                                }
                                return program;
                            }
    ).writes;
    // The last write to each address wins: sort by address, latest first
    auto order = std::views::iota(usize{0}, writes.size()) | std::ranges::to<std::vector>();
    std::ranges::sort(order, std::ranges::greater{}, [&](const usize index) {
        return std::pair{writes.at(index).first, index};
    });
    const auto duplicates
        = std::ranges::unique(order, {}, [&](const usize index) { return writes.at(index).first; });
    order.erase(duplicates.begin(), duplicates.end());
    return sum(order | std::views::transform([&](const usize index) {
                   return static_cast<Result>(writes.at(index).second);
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return run(input, [](const Mask mask, const u64 address, const u64 value) {
        return std::vector{Write{address, (value & mask.floating) | mask.ones}};
    });
}

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
// Spreads the low bits of `bits` over the set bits of `mask`
[[nodiscard]] constexpr auto deposit(
    const u64 bits,
    const u64 mask
) -> u64 {
    return std::ranges::fold_left(
               std::views::iota(u64{0}, u64{36}) // 36-bit values
                   | std::views::filter([&](const u64 bit) { return ((mask >> bit) & 1U) != 0; }),
               std::pair{u64{0}, u64{0}},
               [&](const std::pair<u64, u64> state, const u64 bit) {
                   const auto [result, index] = state;
                   return std::pair{result | (((bits >> index) & 1U) << bit), index + 1};
               }
    ).first;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return run(input, [](const Mask mask, const u64 address, const u64 value) {
        const auto base = (address | mask.ones) & ~mask.floating;
        return std::views::iota(u64{0}, u64{1} << static_cast<u64>(std::popcount(mask.floating)))
             | std::views::transform([&](const u64 bits) {
                   return Write{base | deposit(bits, mask.floating), value};
               })
             | std::ranges::to<std::vector>();
    });
}
// NOLINTEND(bugprone-easily-swappable-parameters)

namespace tests {
inline constexpr auto input              = R"(mask = XXXXXXXXXXXXXXXXXXXXXXXXXXXXX1XXXX0X
mem[8] = 11
mem[7] = 101
mem[8] = 0
)";
inline constexpr auto expected_result_p1 = Result{165};
inline constexpr auto input_p2           = R"(mask = 000000000000000000000000000000X1001X
mem[42] = 100
mask = 00000000000000000000000000000000X0XX
mem[26] = 1
)";
inline constexpr auto expected_result_p2 = Result{208};

inline constexpr auto puzzle_expected_p1 = Result{7817357407588};
inline constexpr auto puzzle_expected_p2 = Result{4335927555692};
} // namespace tests

} // namespace aoc::y2020::day14
