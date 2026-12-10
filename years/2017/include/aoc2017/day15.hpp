#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day15.hpp>

#include <string_view>

namespace aoc::y2017::day15 {

// Lehmer (Park-Miller) generator: value <- value * factor mod 2^31 - 1
struct Lehmer {
    static constexpr auto modulus = (u64{1} << 31U) - 1; // Mersenne prime: reduce by shift + add

    u64 value;
    u64 factor;

    constexpr auto next() noexcept -> u64 {
        const auto next_value = value * factor;
        value                 = (next_value & modulus) + (next_value >> 31U);
        if (value >= modulus) { value -= modulus; }
        return value;
    }

    // Next value that is a multiple of `multiple`, a power of two
    constexpr auto next_multiple(const u64 multiple) noexcept -> u64 {
        repeat_until([&] { return (next() & (multiple - 1)) == 0; });
        return value;
    }
};

// Powers of two the values of each generator must be multiples of
struct Multiples {
    u64 a;
    u64 b;
};

// Pairs among the first `pairs` whose lowest 16 bits match
[[nodiscard]] constexpr auto judge(
    const std::string_view input,
    const usize            pairs,
    const Multiples        multiples
) -> Result {
    constexpr auto low_bits = u64{(1U << 16U) - 1};
    const auto     starts   = integers<u64>(input);
    auto           a = Lehmer{.value = starts.at(0), .factor = 16807}; // 7^5, Park-Miller MINSTD
    auto           b = Lehmer{.value = starts.at(1), .factor = 48271}; // MINSTD revised multiplier
    return static_cast<Result>(count_true(pairs, [&] {
        return ((a.next_multiple(multiples.a) ^ b.next_multiple(multiples.b)) & low_bits) == 0;
    }));
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const usize            pairs = 40'000'000
) -> Result {
    return judge(input, pairs, {.a = 1, .b = 1});
}

[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const usize            pairs = 5'000'000
) -> Result {
    return judge(input, pairs, {.a = 4, .b = 8});
}

namespace tests {
inline constexpr auto input              = "Generator A starts with 65\n"
                                           "Generator B starts with 8921\n";
inline constexpr auto pairs_p1           = usize{5};
inline constexpr auto expected_result_p1 = Result{1};
inline constexpr auto pairs_p2           = usize{1056};
inline constexpr auto expected_result_p2 = Result{1};

inline constexpr auto puzzle_expected_p1 = Result{600};
inline constexpr auto puzzle_expected_p2 = Result{313};
} // namespace tests

} // namespace aoc::y2017::day15
