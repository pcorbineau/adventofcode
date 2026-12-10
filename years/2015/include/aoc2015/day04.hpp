#pragma once
#include <aoc/iterate.hpp>
#include <aoc/md5.hpp>
#include <aoc/parallel_map.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day04.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <iterator>
#include <optional>
#include <ranges>
#include <string_view>

namespace aoc::y2015::day04 {

inline constexpr usize batch_size = 32768;

// Adds `byte` at `position` of a little-endian MD5 block
constexpr auto put_byte(
    md5_detail::Block& block,
    const usize        position,
    const u8           byte
) -> void {
    block.at(position / 4) |= u32{byte} << ((position % 4) * 8);
}

// MD5 block holding the key alone, ready for the digits to follow
struct KeyBlock {
    md5_detail::Block block;
    usize             size;
};

[[nodiscard]] constexpr auto key_block(const std::string_view key) -> KeyBlock {
    auto block = md5_detail::Block{};
    std::ranges::for_each(std::views::enumerate(key), [&](const auto indexed) {
        const auto [position, letter] = indexed;
        put_byte(block, static_cast<usize>(position), static_cast<u8>(letter));
    });
    return {.block = block, .size = key.size()};
}

// First word of the MD5 of `key` followed by `number`, as a single block
[[nodiscard]] constexpr auto first_md5_word(
    const KeyBlock& key,
    const usize     number
) -> u32 {
    auto        base   = key.block;
    auto        digits = std::array<char, 24>{};
    // Leave room for the 0x80 terminator that to_chars does not write
    auto* const end    = std::to_chars(digits.begin(), std::prev(digits.end()), number).ptr;
    *end               = static_cast<char>(0x80);
    const auto count   = static_cast<usize>(std::ranges::distance(digits.begin(), end));
    std::ranges::for_each(std::views::iota(usize{0}, count + 1), [&](const usize i) {
        put_byte(base, key.size + i, static_cast<u8>(digits.at(i)));
    });
    base.at(14) = static_cast<u32>((key.size + count) * 8);
    auto state  = md5_detail::State{0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476};
    md5_detail::compress(state, base);
    return state.at(0);
}

// Lowest number from `from` whose hash, salted by `input`, has its first word masked to 0
[[nodiscard]] constexpr auto mine(
    const u32              mask,
    const std::string_view input,
    const usize            from
) -> Result {
    const auto key   = strip(input);
    const auto base  = key_block(key);
    auto       start = from;
    auto       found = std::optional<usize>{};
    repeat_until([&] {
        const auto batch  = parallel_map(batch_size, [&](const usize offset) {
            return (first_md5_word(base, start + offset) & mask) == 0;
        });
        const auto offset = index_of(batch, true);
        if (offset < batch.size()) { found = start + offset; }
        start += batch_size;
        return found.has_value();
    });
    return static_cast<Result>(found.value_or(0));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return mine(0xf0ffff, input, 1);
}

// Six zeros imply five: start the search from part 1
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return mine(0xffffff, input, static_cast<usize>(part1(input)));
}

namespace tests {
inline constexpr auto input              = "abcdef";
inline constexpr auto expected_result_p1 = Result{609043};

inline constexpr auto puzzle_expected_p1 = Result{346386};
inline constexpr auto puzzle_expected_p2 = Result{9958218};
} // namespace tests

} // namespace aoc::y2015::day04
