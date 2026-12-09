#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2017/inputs/day10.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2017::day10 {

inline constexpr auto list_size = usize{256};

struct Knot {
    std::vector<u8> list;
    usize           position;
    usize           skip;
};

[[nodiscard]] constexpr auto twist(
    Knot        knot,
    const usize length
) -> Knot {
    const auto size  = knot.list.size();
    const auto first = knot.list.begin() + static_cast<isize>(knot.position);
    if (knot.position + length <= size) {
        std::reverse(first, first + static_cast<isize>(length));
    } else {
        std::ranges::for_each(std::views::iota(usize{0}, length / 2), [&](const usize offset) {
            std::swap(
                knot.list.at((knot.position + offset) % size),
                knot.list.at((knot.position + length - 1 - offset) % size)
            );
        });
    }
    knot.position = (knot.position + length + knot.skip) % size;
    ++knot.skip;
    return knot;
}

// The list after tying every length, `rounds` times
[[nodiscard]] constexpr auto tie_lengths(
    const usize size,
    auto&&      lengths,
    const usize rounds = 1
) -> std::vector<u8> {
    const auto knot = std::ranges::fold_left(
        std::views::iota(usize{0}, rounds),
        Knot{
            .list = std::views::iota(usize{0}, size)
                  | std::views::transform([](const usize value) { return static_cast<u8>(value); })
                  | std::ranges::to<std::vector>(),
            .position = 0,
            .skip     = 0,
        },
        [&](Knot current, const usize /* round */) {
            return std::ranges::fold_left(lengths, std::move(current), twist);
        }
    );
    return knot.list;
}

// Dense hash of `text`
[[nodiscard]] constexpr auto knot_hash(const std::string_view text) -> std::array<
    u8,
    16> {
    constexpr auto rounds  = 64;
    constexpr auto suffix  = std::array<usize, 5>{17, 31, 73, 47, 23};
    auto           lengths = text
                 | std::views::transform([](const char c) { return static_cast<usize>(c); })
                 | std::ranges::to<std::vector>();
    lengths.insert(lengths.end(), suffix.begin(), suffix.end());
    const auto sparse = tie_lengths(list_size, lengths, rounds);
    auto       dense  = std::array<u8, 16>{};
    std::ranges::copy(
        sparse | std::views::chunk(16) | std::views::transform([](const auto block) {
            return static_cast<u8>(std::ranges::fold_left(block, 0, std::bit_xor{}));
        }),
        dense.begin()
    );
    return dense;
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const usize            size = list_size
) -> Result {
    const auto list = tie_lengths(size, integers<usize>(input));
    return Result{list.at(0)} * Result{list.at(1)};
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    constexpr auto digits = std::string_view{"0123456789abcdef"};
    return knot_hash(strip(input))
         | std::views::transform([&](const u8 byte) {
               return std::array{digits.at(byte / 16), digits.at(byte % 16)};
           })
         | std::views::join
         | std::ranges::to<std::string>();
}

namespace tests {
inline constexpr auto input_p1           = "3,4,1,5\n";
inline constexpr auto size_p1            = usize{5};
inline constexpr auto expected_result_p1 = Result{12};
inline constexpr auto input_p2           = "AoC 2017\n";
inline constexpr auto expected_result_p2 = "33efeb34ea91902bb2f59c9920caa6cd";

inline constexpr auto puzzle_expected_p1 = Result{7888};
inline constexpr auto puzzle_expected_p2 = "decdf7d377879877173b7f2fb131cf1b";
} // namespace tests

} // namespace aoc::y2017::day10
