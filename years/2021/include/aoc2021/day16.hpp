#pragma once
#include <aoc/core.hpp>
#include <aoc2021/inputs/day16.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2021::day16 {

struct Packet {
    Result version_sum;
    Result value;
};

class Decoder {
  public:
    constexpr explicit Decoder(const std::string_view hex)
        : bits_{
              hex
              | std::views::transform([](const char digit) {
                    const auto nibble = digit <= '9' ? digit - '0' : digit - 'A' + 10;
                    return std::views::iota(0, 4)
                         | std::views::reverse
                         | std::views::transform([nibble](const i32 bit) {
                               return ((nibble >> bit) & 1) != 0;
                           });
                })
              | std::views::join
              | std::ranges::to<std::vector>()
          } {}

    [[nodiscard]] constexpr auto packet() -> Packet {
        const auto version = read(3);
        const auto type    = read(3);
        if (type == 4) { return {.version_sum = version, .value = literal()}; }

        auto subpackets = std::vector<Packet>{};
        if (read(1) == 0) {
            const auto length = static_cast<usize>(read(15));
            const auto end    = position_ + length;
            repeat_until([&] {
                subpackets.push_back(packet());
                return position_ >= end;
            });
        } else {
            subpackets = std::views::iota(Result{0}, read(11))
                       | std::views::transform([this](const Result) { return packet(); })
                       | std::ranges::to<std::vector>();
        }
        return {
            .version_sum = version + sum(subpackets | std::views::transform(&Packet::version_sum)),
            .value       = operate(type, subpackets),
        };
    }

  private:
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
            value           = (value * 16) + read(4);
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
        case 5:  return static_cast<Result>(values[0] > values[1]);
        case 6:  return static_cast<Result>(values[0] < values[1]);
        default: return static_cast<Result>(values[0] == values[1]);
        }
    }

    std::vector<bool> bits_;
    usize             position_{};
};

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
