#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2021/inputs/day16.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2021::day16 {

// BITS field widths, in bits
inline constexpr auto version_bits  = usize{3};
inline constexpr auto type_bits     = usize{3};
inline constexpr auto length_bits   = usize{15}; // length type 0: subpackets size
inline constexpr auto count_bits    = usize{11}; // length type 1: subpacket count
inline constexpr auto literal_group = usize{4};  // after a "more groups" bit
inline constexpr auto literal_type  = Result{4};

struct Packet {
    Result version_sum;
    Result value;
};

// NOLINTBEGIN(misc-no-recursion)
class Decoder {
  public:
    constexpr explicit Decoder(const std::string_view hex)
        : bits_{
              hex
                  | std::views::transform([](const char digit) {
                        const auto nibble
                            = static_cast<u32>(digit <= '9' ? digit - '0' : digit - 'A' + 10);
                        return std::views::iota(0U, 4U)
                             | std::views::reverse
                             | std::views::transform([nibble](const u32 bit) {
                                   return ((nibble >> bit) & 1U) != 0;
                               });
                    })
                  | std::views::join
                  | std::ranges::to<std::vector>(),
          } {}

    [[nodiscard]] constexpr auto packet() -> Packet {
        const auto version = read(version_bits);
        const auto type    = read(type_bits);
        if (type == literal_type) { return {.version_sum = version, .value = literal()}; }

        auto subpackets = std::vector<Packet>{};
        if (read(1) == 0) {
            const auto length = static_cast<usize>(read(length_bits));
            const auto end    = position_ + length;
            subpackets        = packets_until(end, {});
        } else {
            subpackets = std::views::iota(Result{0}, read(count_bits))
                       | std::views::transform([this](const Result) { return packet(); })
                       | std::ranges::to<std::vector>();
        }
        return {
            .version_sum = version + sum(subpackets | std::views::transform(&Packet::version_sum)),
            .value       = operate(type, subpackets),
        };
    }

  private:
    [[nodiscard]] constexpr auto packets_until(
        const usize         end,
        std::vector<Packet> packets
    ) -> std::vector<Packet> {
        if (position_ >= end) { return packets; }
        packets.push_back(packet());
        return packets_until(end, std::move(packets));
    }

    [[nodiscard]] constexpr auto read(const usize count) -> Result {
        const auto value = std::ranges::fold_left(
            bits_ | std::views::drop(position_) | std::views::take(count),
            Result{0},
            [](const Result acc, const bool bit) { return (acc * 2) + static_cast<Result>(bit); }
        );
        position_ += count;
        return value;
    }

    [[nodiscard]] constexpr auto literal() -> Result {
        auto value = Result{0};
        repeat_until([&] {
            const auto last = read(1) == 0;
            value           = (value * 16) + read(literal_group); // 16 = 2^literal_group
            return last;
        });
        return value;
    }

    [[nodiscard]] static constexpr auto operate(
        const Result               type,
        const std::vector<Packet>& subpackets
    ) -> Result {
        const auto values = subpackets | std::views::transform(&Packet::value);
        switch (type) {
        case 0:  return sum(values);
        case 1:  return product(values);
        case 2:  return std::ranges::min(values);
        case 3:  return std::ranges::max(values);
        case 5:  return static_cast<Result>(subpackets.at(0).value > subpackets.at(1).value);
        case 6:  return static_cast<Result>(subpackets.at(0).value < subpackets.at(1).value);
        default: return static_cast<Result>(subpackets.at(0).value == subpackets.at(1).value);
        }
    }

    std::vector<bool> bits_;
    usize             position_{};
};

// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return Decoder{strip(input)}.packet().version_sum;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return Decoder{strip(input)}.packet().value;
}

namespace tests {
inline constexpr auto input              = "A0016C880162017C3686B18A3D4780\n";
inline constexpr auto input_p2           = "9C0141080250320F1802104A08\n";
inline constexpr auto expected_result_p1 = Result{31};
inline constexpr auto expected_result_p2 = Result{1};

inline constexpr auto puzzle_expected_p1 = Result{927};
inline constexpr auto puzzle_expected_p2 = Result{1725277876501};
} // namespace tests

} // namespace aoc::y2021::day16
