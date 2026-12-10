#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day21.hpp>

#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2018::day21 {

// The puzzle programs hash register values until one equals register 0. Decompiled, with the
// seed of instruction 7 and the multiplier of instruction 11, the halting values are:
// Values are 24 bits, consumed a byte at a time
inline constexpr auto value_mask = (u64{1} << 24U) - 1;
inline constexpr auto byte_mask  = (u64{1} << 8U) - 1;

struct Hasher {
    u64 seed       = 0;
    u64 multiplier = 0;
    u64 value      = 0;

    // Next value compared to register 0
    constexpr auto next() -> u64 {
        auto bytes = value | (u64{1} << 16U); // at least three bytes
        value      = seed;
        repeat_until([&] {
            value = (((value + (bytes & byte_mask)) & value_mask) * multiplier) & value_mask;
            if (bytes <= byte_mask) { return true; }
            bytes >>= 8U;
            return false;
        });
        return value;
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Hasher {
    const auto program = lines(input) | std::views::drop(1) | std::ranges::to<std::vector>();
    // program.at(7): "seti <seed> _ 4", program.at(11): "muli 4 <multiplier> 4"
    return {
        .seed       = integers<u64>(program.at(7)).front(),
        .multiplier = integers<u64>(program.at(11)).at(1),
    };
}

// Register 0 halting the program the soonest
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto hasher = parse_input(input);
    return static_cast<Result>(hasher.next());
}

// Register 0 halting the program the latest: the last value before they cycle
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto hasher = parse_input(input);
    auto seen   = std::vector<bool>(value_mask + 1);
    auto last   = u64{0};
    repeat_until([&] {
        const auto value = hasher.next();
        if (seen.at(value)) { return true; }
        seen.at(value) = true;
        last           = value;
        return false;
    });
    return static_cast<Result>(last);
}

namespace tests {
inline constexpr auto puzzle_expected_p1 = Result{12213578};
inline constexpr auto puzzle_expected_p2 = Result{5310683};
} // namespace tests

} // namespace aoc::y2018::day21
