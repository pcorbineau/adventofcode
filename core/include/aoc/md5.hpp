#pragma once

#include <aoc/types.hpp>

#include <array>
#include <string_view>

namespace aoc {

namespace detail {
// clang-format off
inline constexpr auto md5_shifts = std::array<u32, 16>{7, 12, 17, 22, 5, 9, 14, 20, 4, 11, 16, 23, 6, 10, 15, 21};
inline constexpr auto md5_sines = std::array<u32, 64>{
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
    0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be, 0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
    0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
    0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c, 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
    0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
    0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1, 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391,
};
inline constexpr auto md5_words = std::array<u8, 64>{
    0, 1, 2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,
    1, 6, 11, 0,  5,  10, 15, 4,  9,  14, 3,  8,  13, 2,  7,  12,
    5, 8, 11, 14, 1,  4,  7,  10, 13, 0,  3,  6,  9,  12, 15, 2,
    0, 7, 14, 5,  12, 3,  10, 1,  8,  15, 6,  13, 4,  11, 2,  9,
};
// clang-format on
} // namespace detail

// MD5 digest words (little-endian) of a message of at most 55 bytes: a single padded block.
// Hot in brute-force searches: optimised even in Debug builds.
#if defined(__GNUC__) and not defined(__clang__)
[[gnu::optimize("O2")]]
#endif
[[nodiscard]] constexpr auto md5_short(const std::string_view message) -> std::array<
    u32,
    4> {
    // Raw pointers and shifts: no calls left in the hot loops of unoptimised builds
    // NOLINTBEGIN(cppcoreguidelines-pro-bounds-pointer-arithmetic)
    auto        words  = std::array<u32, 16>{};
    u32* const  block  = words.data();
    const char* bytes  = message.data();
    const usize length = message.size();
    for (usize i = 0; i < length; ++i) {
        block[i / 4] |= u32{static_cast<u8>(bytes[i])} << ((i % 4) * 8);
    }
    block[length / 4] |= u32{0x80} << ((length % 4) * 8);
    block[14]          = static_cast<u32>(length * 8);

    constexpr auto   initial = std::array<u32, 4>{0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476};
    const u32* const sines   = detail::md5_sines.data();
    const u8* const  word    = detail::md5_words.data();
    const u32* const shifts  = detail::md5_shifts.data();
    auto [a, b, c, d]        = initial;
    for (usize i = 0; i < 64; ++i) {
        const usize round = i / 16;
        u32         f     = c ^ (b | ~d);
        if (round == 0) {
            f = (b & c) | (~b & d);
        } else if (round == 1) {
            f = (d & b) | (~d & c);
        } else if (round == 2) {
            f = b ^ c ^ d;
        }
        const u32 mixed  = a + f + sines[i] + block[word[i]];
        const u32 shift  = shifts[(round * 4) + (i % 4)];
        a                = d;
        d                = c;
        c                = b;
        b               += (mixed << shift) | (mixed >> (32 - shift));
    }
    // NOLINTEND(cppcoreguidelines-pro-bounds-pointer-arithmetic)
    return {initial.at(0) + a, initial.at(1) + b, initial.at(2) + c, initial.at(3) + d};
}

} // namespace aoc
