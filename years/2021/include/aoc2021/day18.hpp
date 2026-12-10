#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2021/inputs/day18.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day18 {

struct Regular {
    Result value;
    i32    depth;
};

// A snailfish number as its regular numbers in order, with their nesting depth
using Number = std::vector<Regular>;

[[nodiscard]] constexpr auto parse_number(const std::string_view line) -> Number {
    auto depth = i32{0};
    return std::ranges::fold_left(line, Number{}, [&](Number number, const char symbol) {
        if (symbol == '[') { ++depth; }
        if (symbol == ']') { --depth; }
        if (symbol >= '0' and symbol <= '9') {
            number.push_back({.value = symbol - '0', .depth = depth});
        }
        return number;
    });
}

// Applies the first explode or split, false if none applies
[[nodiscard]] constexpr auto reduce_once(Number& number) -> bool {
    const auto exploding
        = std::ranges::find_if(number, [](const Regular& regular) { return regular.depth > 4; });
    if (exploding != number.end()) {
        const auto left = static_cast<usize>(exploding - number.begin());
        if (left > 0) { number.at(left - 1).value += number.at(left).value; }
        if (left + 2 < number.size()) { number.at(left + 2).value += number.at(left + 1).value; }
        number.at(left) = {.value = 0, .depth = 4};
        number.erase(number.begin() + static_cast<isize>(left) + 1);
        return true;
    }
    const auto splitting
        = std::ranges::find_if(number, [](const Regular& regular) { return regular.value >= 10; });
    if (splitting != number.end()) {
        const auto [value, depth] = *splitting;
        *splitting                = {.value = value / 2, .depth = depth + 1};
        number.insert(splitting + 1, {.value = (value + 1) / 2, .depth = depth + 1});
        return true;
    }
    return false;
}

[[nodiscard]] constexpr auto
add(Number        lhs,
    const Number& rhs) -> Number {
    lhs.append_range(rhs);
    std::ranges::for_each(lhs, [](Regular& regular) { ++regular.depth; });
    repeat_until([&] { return not reduce_once(lhs); });
    return lhs;
}

// Pairs are collapsed as soon as both halves are known
[[nodiscard]] constexpr auto magnitude(const Number& number) -> Result {
    return std::ranges::fold_left(
               number,
               Number{},
               [](Number stack, const Regular regular) {
                   stack.push_back(regular);
                   repeat_until([&] {
                       const auto size = stack.size();
                       if (size < 2 or stack.at(size - 1).depth != stack.at(size - 2).depth) {
                           return true;
                       }
                       const auto right = stack.back();
                       stack.pop_back();
                       stack.back() = {
                           .value = (3 * stack.back().value) + (2 * right.value),
                           .depth = right.depth - 1,
                       };
                       return false;
                   });
                   return stack;
               }
    )
        .front()
        .value;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto numbers
        = lines(input) | std::views::transform(parse_number) | std::ranges::to<std::vector>();
    return magnitude(std::ranges::fold_left(numbers | std::views::drop(1), numbers.front(), add));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto numbers
        = lines(input) | std::views::transform(parse_number) | std::ranges::to<std::vector>();
    const auto indices = std::views::iota(usize{0}, numbers.size());
    return std::ranges::max(
        std::views::cartesian_product(indices, indices)
        | std::views::filter([](const auto pair) { return std::get<0>(pair) != std::get<1>(pair); })
        | std::views::transform([&](const auto pair) {
              return magnitude(add(numbers.at(std::get<0>(pair)), numbers.at(std::get<1>(pair))));
          })
    );
}

namespace tests {
inline constexpr auto input              = R"([[[0,[5,8]],[[1,7],[9,6]]],[[4,[1,2]],[[1,4],2]]]
[[[5,[2,8]],4],[5,[[9,9],0]]]
[6,[[[6,2],[5,6]],[[7,6],[4,7]]]]
[[[6,[0,7]],[0,9]],[4,[9,[9,0]]]]
[[[7,[6,4]],[3,[1,3]]],[[[5,5],1],9]]
[[6,[[7,3],[3,2]]],[[[3,8],[5,7]],4]]
[[[[5,4],[7,7]],8],[[8,3],8]]
[[9,3],[[9,9],[6,[4,9]]]]
[[2,[[7,7],7]],[[5,8],[[9,3],[0,2]]]]
[[[[5,2],5],[8,[3,7]]],[[5,[7,5]],[4,4]]]
)";
inline constexpr auto expected_result_p1 = Result{4140};
inline constexpr auto expected_result_p2 = Result{3993};

inline constexpr auto puzzle_expected_p1 = Result{3411};
inline constexpr auto puzzle_expected_p2 = Result{4680};
} // namespace tests

} // namespace aoc::y2021::day18
