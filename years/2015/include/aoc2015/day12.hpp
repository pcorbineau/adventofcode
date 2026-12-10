#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day12.hpp>

#include <string_view>

namespace aoc::y2015::day12 {

// Recursive descent over the JSON document, summing its numbers
// NOLINTBEGIN(misc-no-recursion)
struct Parser {
    std::string_view text;
    bool             skip_red;
    usize            position = 0;

    struct Value {
        Result sum;
        bool   red;
    };

    [[nodiscard]] constexpr auto peek() const -> char { return text.at(position); }

    // Parses the values of an array or object up to `close`, keys included
    [[nodiscard]] constexpr auto elements(const char close) -> Value {
        ++position;
        return remaining_elements(close);
    }

    [[nodiscard]] constexpr auto remaining_elements(const char close) -> Value {
        if (peek() == close) {
            ++position;
            return {.sum = 0, .red = false};
        }
        if (peek() == ',' or peek() == ':') { ++position; }
        const auto value = parse();
        const auto rest  = remaining_elements(close);
        return {.sum = value.sum + rest.sum, .red = value.red or rest.red};
    }

    [[nodiscard]] constexpr auto parse() -> Value {
        switch (peek()) {
        case '[': return {.sum = elements(']').sum, .red = false};
        case '{': {
            const auto object = elements('}');
            return {.sum = skip_red and object.red ? 0 : object.sum, .red = false};
        }
        case '"': {
            const auto end  = text.find('"', position + 1);
            const auto word = text.substr(position + 1, end - position - 1);
            position        = end + 1;
            return {.sum = 0, .red = word == "red"};
        }
        default: {
            const auto end    = text.find_first_not_of("-0123456789", position);
            const auto number = parse_integer<Result>(text.substr(position, end - position));
            position          = end;
            return {.sum = number, .red = false};
        }
        }
    }
};
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return Parser{.text = strip(input), .skip_red = false}.parse().sum;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return Parser{.text = strip(input), .skip_red = true}.parse().sum;
}

namespace tests {
inline constexpr auto input              = R"({"a":[1,{"c":"red","b":2},3],"d":{"e":-1}})";
inline constexpr auto expected_result_p1 = Result{5};
inline constexpr auto expected_result_p2 = Result{3};

inline constexpr auto puzzle_expected_p1 = Result{119433};
inline constexpr auto puzzle_expected_p2 = Result{68466};
} // namespace tests

} // namespace aoc::y2015::day12
