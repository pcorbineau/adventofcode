#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2018/elfcode.hpp>
#include <aoc2018/inputs/day16.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2018::day16 {

struct Sample {
    Registers             before;
    std::array<Result, 4> instruction; // opcode number, a, b, c
    Registers             after;

    // Bit `i` set when opcode `i` behaves like the sample
    [[nodiscard]] constexpr auto candidates() const -> u32 {
        return std::ranges::fold_left(
            std::views::iota(usize{0}, opcode_names.size()),
            u32{0},
            [this](const u32 acc, const usize opcode) {
                const auto [_, a, b, c] = instruction;
                const auto matches
                    = execute({.opcode = opcode, .a = a, .b = b, .c = c}, before) == after;
                return acc | (matches ? u32{1} << opcode : 0U);
            }
        );
    }
};

[[nodiscard]] constexpr auto parse_samples(const std::string_view input) -> std::vector<Sample> {
    const auto values = integers<Result>(input.substr(0, input.find("\n\n\n")));
    return values
         | std::views::chunk(3 * 4) // before, instruction, after: 4 values each
         | std::views::transform([](const auto chunk) {
               auto sample = Sample{};
               std::ranges::copy(chunk | std::views::take(4), sample.before.begin());
               std::ranges::copy(
                   chunk | std::views::drop(4) | std::views::take(4),
                   sample.instruction.begin()
               );
               std::ranges::copy(chunk | std::views::drop(8), sample.after.begin());
               return sample;
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::count_if(parse_samples(input), [](const Sample& sample) {
        return std::popcount(sample.candidates()) >= 3;
    });
}

// Runs the program once the opcode numbers are deduced from the samples
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto candidates = std::array<u32, opcode_names.size()>{};
    candidates.fill((1U << opcode_names.size()) - 1); // any opcode
    std::ranges::for_each(parse_samples(input), [&](const Sample& sample) {
        candidates.at(static_cast<usize>(sample.instruction.front())) &= sample.candidates();
    });
    // Opcodes with a single candidate rule it out for the others
    repeat_until([&] {
        const auto known = std::ranges::fold_left(
            candidates
                | std::views::filter([](const u32 bits) { return std::has_single_bit(bits); }),
            u32{0},
            std::bit_or{}
        );
        std::ranges::for_each(candidates, [known](u32& bits) {
            if (not std::has_single_bit(bits)) { bits &= ~known; }
        });
        return std::ranges::all_of(candidates, [](const u32 bits) {
            return std::has_single_bit(bits);
        });
    });
    return std::ranges::fold_left(
               lines(input.substr(input.find("\n\n\n"))),
               Registers{},
               [&](const Registers& registers, const std::string_view line) {
                   const auto chunk  = integers<Result>(line);
                   const auto opcode = candidates.at(static_cast<usize>(chunk.at(0)));
                   return execute(
                       {
                           .opcode = static_cast<usize>(std::countr_zero(opcode)),
                           .a      = chunk.at(1),
                           .b      = chunk.at(2),
                           .c      = chunk.at(3),
                       },
                       registers
                   );
               }
    ).front();
}

namespace tests {
inline constexpr auto input              = R"(Before: [3, 2, 1, 1]
9 2 1 2
After:  [3, 2, 2, 1]



0 0 0 0
)";
inline constexpr auto expected_result_p1 = Result{1};

inline constexpr auto puzzle_expected_p1 = Result{529};
inline constexpr auto puzzle_expected_p2 = Result{573};
} // namespace tests

} // namespace aoc::y2018::day16
