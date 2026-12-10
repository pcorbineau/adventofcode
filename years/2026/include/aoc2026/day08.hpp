#pragma once
#include <aoc/text.hpp>
#include <aoc2026/inputs/day08.hpp>

#include <algorithm>
#include <bit>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2026::day08 {

struct Password {
    std::string_view seed;
    usize            start;
    usize            length;
};
// "Key: value" -> "value"
[[nodiscard]] constexpr auto parse_line(std::string_view line) -> std::string_view {
    const auto colon = line.find(':');
    return strip(colon == std::string_view::npos ? line : line.substr(colon + 1));
}

[[nodiscard]] constexpr auto parse_input(std::string_view input) -> Password {
    const auto values
        = lines(input) | std::views::transform(parse_line) | std::ranges::to<std::vector>();
    return {
        .seed   = values.at(0),
        .start  = parse_integer<usize>(values.at(1)),
        .length = parse_integer<usize>(values.at(2)),
    };
}

// Step k appends reverse(output[k-1, 2k-1)), so with a seed of n >= 2
// characters the length after step k is n + k(k+1)/2.
class LazyOutput {
  public:
    constexpr explicit LazyOutput(std::string_view seed) : seed_{seed} {}

    [[nodiscard]] constexpr auto at(usize pos) const -> char {
        // A 1-character seed only repeats itself
        if (seed_.size() == 1) { return seed_.front(); }
        // Each map-back shrinks pos to ~sqrt(2 * pos): 64 rounds is plenty, and
        // seed positions are fixed points
        constexpr usize max_rounds = 64;
        const auto      source     = std::ranges::fold_left(
            std::views::iota(usize{0}, max_rounds),
            pos,
            [this](const usize p, usize /*round*/) { return p < seed_.size() ? p : map_back(p); }
        );
        return seed_.at(source);
    }

  private:
    [[nodiscard]] constexpr auto length_after(usize step) const -> usize {
        return seed_.size() + (step * (step + 1) / 2);
    }

    // Smallest step whose resulting length exceeds pos
    [[nodiscard]] constexpr auto step_containing(usize pos) const -> usize {
        // Upper bound just above sqrt(2 * pos), far from overflow
        const auto shift = (static_cast<usize>(std::bit_width(pos)) / 2) + 1;
        const auto upper = usize{1} << shift;
        return *std::ranges::partition_point(
            std::views::iota(usize{1}, upper + 1),
            [this, pos](const usize step) { return length_after(step) <= pos; }
        );
    }

    // Earlier position this character was copied from
    [[nodiscard]] constexpr auto map_back(usize pos) const -> usize {
        const auto step   = step_containing(pos);
        const auto before = length_after(step - 1);
        return (step - 1) + (step - 1 - (pos - before));
    }

    std::string_view seed_;
};

[[nodiscard]] constexpr auto fast_algorithm(const Password& password) -> std::string {
    const LazyOutput output{password.seed};
    const auto       first = password.start - 1;
    return std::views::iota(first, first + password.length)
         | std::views::transform([&output](const usize pos) { return output.at(pos); })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part1(std::string_view input) -> std::string {
    const auto password = parse_input(input);
    return fast_algorithm(password);
}
[[nodiscard]] constexpr auto part2(std::string_view input) -> std::string {
    auto password   = parse_input(input);
    password.start += 100'000'000'000'000;
    return fast_algorithm(password);
}

namespace tests {
inline constexpr auto input              = R"(Seed: abcde
Password start: 60
Password length: 8
)";
inline constexpr auto expected_result_p1 = "dceacbed";
inline constexpr auto expected_result_p2 = "edebcaac";

inline constexpr auto puzzle_expected_p1 = "vgqwghpqwmbhpqvq";
inline constexpr auto puzzle_expected_p2 = "mbqpqvgmbhpwqvgm";

} // namespace tests

} // namespace aoc::y2026::day08
