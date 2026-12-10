#pragma once
#include <aoc/text.hpp>
#include <aoc2021/inputs/day24.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day24 {

// The program repeats one 18-instruction block per digit, differing only by three constants:
// it pushes `digit + offset` on a base-26 stack (divisor 1), or pops (divisor 26) and
// pushes back unless `digit == popped + check`. z is 0 when every pop matches.
inline constexpr auto block_size = usize{18};

struct Block {
    bool   pops;
    Result check;
    Result offset;
};

// digits[second] = digits[first] + delta
struct Constraint {
    usize  first;
    usize  second;
    Result delta;
};

[[nodiscard]] constexpr auto constraints(const std::string_view input) -> std::vector<Constraint> {
    const auto program  = lines(input) | std::ranges::to<std::vector>();
    const auto constant = [](const std::string_view line) {
        return parse_integer<Result>(line.substr(line.rfind(' ') + 1));
    };
    const auto blocks = std::views::iota(usize{0}, program.size() / block_size)
                      | std::views::transform([&](const usize index) {
                            // lines 4, 5, 15 of a block: "div z 26", "add x -11", "add y 14"
                            const auto start = index * block_size;
                            return Block{
                                .pops   = constant(program.at(start + 4)) == 26,
                                .check  = constant(program.at(start + 5)),
                                .offset = constant(program.at(start + 15)),
                            };
                        })
                      | std::ranges::to<std::vector>();
    auto stack  = std::vector<usize>{};
    auto result = std::vector<Constraint>{};
    std::ranges::for_each(std::views::iota(usize{0}, blocks.size()), [&](const usize index) {
        if (not blocks.at(index).pops) {
            stack.push_back(index);
            return;
        }
        const auto first = stack.back();
        stack.pop_back();
        result.push_back({
            .first  = first,
            .second = index,
            .delta  = blocks.at(first).offset + blocks.at(index).check,
        });
    });
    return result;
}

// The model number with each pair of linked digits as large (or small) as allowed
[[nodiscard]] constexpr auto model_number(
    const std::string_view input,
    const bool             largest
) -> Result {
    const auto links  = constraints(input);
    auto       digits = std::vector<Result>(links.size() * 2);
    std::ranges::for_each(links, [&](const Constraint& link) {
        digits.at(link.first)
            = largest ? std::min(Result{9}, 9 - link.delta) : std::max(Result{1}, 1 - link.delta);
        digits.at(link.second) = digits.at(link.first) + link.delta;
    });
    return std::ranges::fold_left(digits, Result{0}, [](const Result number, const Result digit) {
        return (number * 10) + digit;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return model_number(input, true);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return model_number(input, false);
}

namespace tests {
// Two digits, the second must equal the first + 2
inline constexpr auto input              = R"(inp w
mul x 0
add x z
mod x 26
div z 1
add x 12
eql x w
eql x 0
mul y 0
add y 25
mul y x
add y 1
mul z y
mul y 0
add y w
add y 5
mul y x
add z y
inp w
mul x 0
add x z
mod x 26
div z 26
add x -3
eql x w
eql x 0
mul y 0
add y 25
mul y x
add y 1
mul z y
mul y 0
add y w
add y 7
mul y x
add z y
)";
inline constexpr auto expected_result_p1 = Result{79};
inline constexpr auto expected_result_p2 = Result{13};

inline constexpr auto puzzle_expected_p1 = Result{94399898949959};
inline constexpr auto puzzle_expected_p2 = Result{21176121611511};
} // namespace tests

} // namespace aoc::y2021::day24
