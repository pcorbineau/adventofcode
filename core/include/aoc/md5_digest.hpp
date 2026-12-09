#pragma once

#include <aoc/types.hpp>

#include <array>
#include <bit>
#include <string>
#include <string_view>
#include <utility>

namespace aoc {

using Md5Digest = std::array<u8, 16>;

namespace md5_detail {

// clang-format off
inline constexpr auto shifts = std::to_array<int>({
    7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
    5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20,
    4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
    6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21,
});

inline constexpr auto sines = std::to_array<u32>({
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
    0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be, 0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
    0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
    0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c, 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
    0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
    0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1, 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391,
});
// clang-format on

using Block = std::array<u32, 16>;
using State = std::array<u32, 4>;

template <usize I>
constexpr auto round(
    State&       s,
    const Block& m
) noexcept -> void {
    constexpr auto group = I / 16;
    auto [a, b, c, d]    = s;
    u32 f                = 0;
    if constexpr (group == 0) {
        f = (b & c) | (~b & d);
    } else if constexpr (group == 1) {
        f = (d & b) | (~d & c);
    } else if constexpr (group == 2) {
        f = b ^ c ^ d;
    } else {
        f = c ^ (b | ~d);
    }
    constexpr auto index  = group == 0 ? I
                          : group == 1 ? ((5 * I) + 1) % 16
                          : group == 2 ? ((3 * I) + 5) % 16
                                       : (7 * I) % 16;
    f                    += a + std::get<I>(sines) + std::get<index>(m);
    s                     = {d, b + std::rotl(f, std::get<I>(shifts)), b, c};
}

// Hot in brute-force searches: optimised even in Debug builds
#if defined(__GNUC__) and not defined(__clang__)
[[gnu::optimize("O2")]]
#endif
constexpr auto compress(
    State&       state,
    const Block& m
) noexcept -> void {
    auto s = state;
    [&]<usize... I>(std::index_sequence<I...>) {
        (round<I>(s, m), ...);
    }(std::make_index_sequence<64>{});
    state = {
        std::get<0>(state) + std::get<0>(s),
        std::get<1>(state) + std::get<1>(s),
        std::get<2>(state) + std::get<2>(s),
        std::get<3>(state) + std::get<3>(s),
    };
}

} // namespace md5_detail

// MD5 of a message of any length
#if defined(__GNUC__) and not defined(__clang__)
[[gnu::optimize("O2")]]
#endif
[[nodiscard]] constexpr auto md5(const std::string_view message) -> Md5Digest {
    auto       state       = md5_detail::State{0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476};
    auto       block       = md5_detail::Block{};
    const auto size        = message.size();
    const auto padded_size = (((size + 8) / 64) + 1) * 64;
    for (usize i = 0; i < padded_size; ++i) {
        u32 byte = 0;
        if (i < size) {
            byte = static_cast<u8>(message.at(i));
        } else if (i == size) {
            byte = 0x80;
        } else if (i >= padded_size - 8) {
            byte = static_cast<u32>(((size * 8) >> ((i - (padded_size - 8)) * 8)) & 0xffU);
        }
        auto& word = block.at((i % 64) / 4);
        word       = (i % 4 == 0 ? 0 : word) | (byte << ((i % 4) * 8));
        if (i % 64 == 63) { md5_detail::compress(state, block); }
    }
    auto digest = Md5Digest{};
    for (usize i = 0; i < digest.size(); ++i) {
        digest.at(i) = static_cast<u8>(state.at(i / 4) >> ((i % 4) * 8));
    }
    return digest;
}

// Lowercase hexadecimal digit `index` (0..31) of `digest`
[[nodiscard]] constexpr auto hex_digit(
    const Md5Digest& digest,
    const usize      index
) -> char {
    const auto nibble = (u32{digest.at(index / 2)} >> (index % 2 == 0 ? 4U : 0U)) & 0xfU;
    return static_cast<char>(nibble < 10 ? '0' + nibble : 'a' + nibble - 10);
}

// Decimal digits of `number`
[[nodiscard]] constexpr auto to_decimal(u64 number) -> std::string {
    auto digits = std::string{};
    do {
        digits.insert(digits.begin(), static_cast<char>('0' + (number % 10)));
        number /= 10;
    } while (number != 0);
    return digits;
}

[[nodiscard]] constexpr auto to_hex(const Md5Digest& digest) -> std::array<
    char,
    32> {
    auto hex = std::array<char, 32>{};
    for (usize i = 0; i < hex.size(); ++i) { hex.at(i) = hex_digit(digest, i); }
    return hex;
}

} // namespace aoc
