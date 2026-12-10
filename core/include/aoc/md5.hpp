#pragma once

#include <aoc/types.hpp>

#include <array>
#include <string_view>

namespace aoc {

using Md5Digest = std::array<u8, 16>;

namespace md5_detail {

// Per-round left rotations (RFC 1321)
// clang-format off
inline constexpr auto shifts = std::to_array<int>({
    7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
    5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20,
    4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
    6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21,
});

// floor(|sin(i + 1)| * 2^32): std::sin is not constexpr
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

inline constexpr auto block_bytes  = usize{sizeof(Block)};
inline constexpr auto length_bytes = usize{sizeof(u64)}; // message bit count ending the padding
inline constexpr auto steps        = usize{4} * 16;      // 4 rounds of 16 operations
inline constexpr auto end_marker   = u32{1U << 7U};      // a single 1 bit after the message

// Initial A, B, C, D: bytes 01 23 45 67 89 ab cd ef then fe dc ba 98 76 54 32 10, little-endian
[[nodiscard]] consteval auto initial_state() -> State {
    auto state = State{};
    for (u32 byte = 0; byte < 16; ++byte) {
        const auto nibble = byte < 8 ? 2 * byte : (2 * (15 - byte)) + 1;
        const auto value = byte < 8 ? (nibble << 4U) | (nibble + 1) : (nibble << 4U) | (nibble - 1);
        state.at(byte / 4) |= value << (8 * (byte % 4));
    }
    return state;
}
static_assert(
    initial_state()
    == State{
        0x67452301,
        0xefcdab89,
        0x98badcfe,
        0x10325476,
    }
);

// clang-format off
inline constexpr auto word_order = std::to_array<u8>({
    0, 1, 2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,
    1, 6, 11, 0,  5,  10, 15, 4,  9,  14, 3,  8,  13, 2,  7,  12,
    5, 8, 11, 14, 1,  4,  7,  10, 13, 0,  3,  6,  9,  12, 15, 2,
    0, 7, 14, 5,  12, 3,  10, 1,  8,  15, 6,  13, 4,  11, 2,  9,
});
// clang-format on

constexpr auto compress(
    State&       state,
    const Block& m
) noexcept -> void {
    // NOLINTBEGIN(cppcoreguidelines-pro-bounds-pointer-arithmetic)
    const u32* const words = m.data();
    const u32* const sine  = sines.data();
    const int* const shift = shifts.data();
    const u8* const  order = word_order.data();
    u32              a     = std::get<0>(state);
    u32              b     = std::get<1>(state);
    u32              c     = std::get<2>(state);
    u32              d     = std::get<3>(state);
    for (usize i = 0; i < steps; ++i) {
        const usize group = i / 16;
        u32         f     = c ^ (b | ~d);
        if (group == 0) {
            f = (b & c) | (~b & d);
        } else if (group == 1) {
            f = (d & b) | (~d & c);
        } else if (group == 2) {
            f = b ^ c ^ d;
        }
        const u32 mixed  = a + f + sine[i] + words[order[i]];
        const u32 count  = static_cast<u32>(shift[i]);
        a                = d;
        d                = c;
        c                = b;
        b               += (mixed << count) | (mixed >> (32U - count));
    }
    // NOLINTEND(cppcoreguidelines-pro-bounds-pointer-arithmetic)
    state = {
        std::get<0>(state) + a,
        std::get<1>(state) + b,
        std::get<2>(state) + c,
        std::get<3>(state) + d,
    };
}

} // namespace md5_detail

// MD5 of a message of any length
[[nodiscard]] constexpr auto md5(const std::string_view message) -> Md5Digest {
    auto       state       = md5_detail::initial_state();
    auto       block       = md5_detail::Block{};
    const auto size        = message.size();
    const auto padded_size = (((size + md5_detail::length_bytes) / md5_detail::block_bytes) + 1)
                           * md5_detail::block_bytes;
    for (usize i = 0; i < padded_size; ++i) {
        u32 byte = 0;
        if (i < size) {
            byte = static_cast<u8>(message.at(i));
        } else if (i == size) {
            byte = md5_detail::end_marker;
        } else if (i >= padded_size - md5_detail::length_bytes) {
            byte = static_cast<u32>(
                ((size * 8) >> ((i - (padded_size - md5_detail::length_bytes)) * 8)) & 0xffU
            );
        }
        auto& word = block.at((i % md5_detail::block_bytes) / 4);
        word       = (i % 4 == 0 ? 0 : word) | (byte << ((i % 4) * 8));
        if (i % md5_detail::block_bytes == md5_detail::block_bytes - 1) {
            md5_detail::compress(state, block);
        }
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

} // namespace aoc
