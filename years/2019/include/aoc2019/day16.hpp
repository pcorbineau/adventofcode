#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2019/inputs/day16.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2019::day16 {

inline constexpr auto phases = 100;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<i32> {
    return strip(input)
         | std::views::transform([](const char digit) { return digit - '0'; })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto to_text(const auto& digits) -> std::string {
    return digits
         | std::views::take(8)
         | std::views::transform([](const i32 digit) { return static_cast<char>('0' + digit); })
         | std::ranges::to<std::string>();
}

// One FFT phase, summing runs of the pattern with prefix sums
[[nodiscard]] constexpr auto phase(const std::vector<i32>& digits) -> std::vector<i32> {
    const auto size     = digits.size();
    auto       prefixes = std::vector<i32>{0};
    std::ranges::for_each(digits, [&](const i32 digit) {
        prefixes.push_back(prefixes.back() + digit);
    });
    const auto runs = [&](const usize first, const usize length) {
        return sum<i32>(
            std::views::iota(first, std::max(first, size))
            | std::views::stride(4 * length)
            | std::views::transform([&](const usize start) {
                  return prefixes.at(std::min(start + length, size)) - prefixes.at(start);
              })
        );
    };
    return std::views::iota(usize{1}, size + 1)
         | std::views::transform([&](const usize length) {
               const auto value = runs(length - 1, length) - runs((3 * length) - 1, length);
               return (value < 0 ? -value : value) % 10;
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    auto digits = parse_input(input);
    std::ranges::for_each(std::views::iota(0, phases), [&](const int) { digits = phase(digits); });
    return to_text(digits);
}

// NOLINTBEGIN(misc-no-recursion)
// C(n, k) mod a prime `modulus` below 5, by Lucas' theorem
[[nodiscard]] constexpr auto binomial(
    const usize n,
    const usize k,
    const usize modulus
) -> usize {
    constexpr auto factorials = std::to_array<usize>({1, 1, 2, 6, 24});
    if (k == 0) { return 1; }
    const auto low_n = n % modulus;
    const auto low_k = k % modulus;
    if (low_k > low_n) { return 0; }
    const auto low = factorials.at(low_n) / (factorials.at(low_k) * factorials.at(low_n - low_k));
    return low * binomial(n / modulus, k / modulus, modulus) % modulus;
}
// NOLINTEND(misc-no-recursion)

// The message lies in the second half, where a phase is a suffix sum:
// after 100 phases, digit i is the sum of C(99 + j, j) * digit (i + j)
[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    struct Term {
        usize shift;
        i32   coefficient;
    };

    const auto digits = parse_input(input);
    const auto offset = parse_integer<usize>(input.substr(0, 7));
    const auto length = (digits.size() * 10'000) - offset;
    const auto terms
        = std::views::iota(usize{0}, length)
        | std::views::transform([](const usize shift) {
              const auto n = shift + phases - 1;
              // Chinese remainder theorem from mod 2 and mod 5
              const auto coefficient
                  = ((5 * binomial(n, shift, 2)) + (6 * binomial(n, shift, 5))) % 10;
              return Term{.shift = shift, .coefficient = static_cast<i32>(coefficient)};
          })
        | std::views::filter([](const Term& term) { return term.coefficient != 0; })
        | std::ranges::to<std::vector>();
    return to_text(
        std::views::iota(usize{0}, usize{8}) | std::views::transform([&](const usize index) {
            return sum<i32>(
                       terms
                       | std::views::take_while([&](const Term& term) {
                             return index + term.shift < length;
                         })
                       | std::views::transform([&](const Term& term) {
                             return term.coefficient
                                  * digits.at((offset + index + term.shift) % digits.size());
                         })
                   )
                 % 10;
        })
    );
}

namespace tests {
inline constexpr auto input_p1           = "80871224585914546619083218645595";
inline constexpr auto input_p2           = "03036732577212944063491565474664";
inline constexpr auto expected_result_p1 = "24176176";
inline constexpr auto expected_result_p2 = "84462026";

inline constexpr auto puzzle_expected_p1 = "19944447";
inline constexpr auto puzzle_expected_p2 = "81207421";
} // namespace tests

} // namespace aoc::y2019::day16
