#pragma once

#include <aoc/types.hpp>

namespace aoc {

// Lehmer (Park-Miller) generator: value <- value * factor mod 2^31 - 1
struct Lehmer {
    static constexpr auto modulus = u64{2147483647};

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
        while ((next() & (multiple - 1)) != 0) {}
        return value;
    }
};

} // namespace aoc
