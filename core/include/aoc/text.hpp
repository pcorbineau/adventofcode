#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <charconv>
#include <concepts>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc {

// Contiguous range of characters (e.g. a split chunk) -> std::string_view
constexpr auto to_string_view = std::views::transform([](const auto& rng) {
    return std::string_view{std::ranges::begin(rng), std::ranges::end(rng)};
});

constexpr auto remove_empty
    = std::views::filter([](const std::string_view str) { return not str.empty(); });

// Non-empty fields of `input` separated by `delimiter`
[[nodiscard]] constexpr auto split(
    const std::string_view input,
    const char             delimiter
) {
    return input | std::views::split(delimiter) | to_string_view | remove_empty;
}

// Non-empty lines of `input`
[[nodiscard]] constexpr auto lines(const std::string_view input) { return split(input, '\n'); }

// Non-empty blocks of `input` separated by blank lines
[[nodiscard]] constexpr auto paragraphs(const std::string_view input) {
    return input | std::views::split(std::string_view{"\n\n"}) | to_string_view | remove_empty;
}

// 0 when `str` does not start with a number
template <std::integral T>
[[nodiscard]] constexpr auto parse_integer(const std::string_view str) -> T {
    T value{};
    std::from_chars(std::to_address(str.begin()), std::to_address(str.end()), value);
    return value;
}

template <std::integral T>
constexpr auto to_integer = std::views::transform(parse_integer<T>);

[[nodiscard]] constexpr auto strip(const std::string_view str) noexcept -> std::string_view {
    constexpr auto pattern = " \t\n\r\f\v";
    const auto     first   = str.find_first_not_of(pattern);
    if (first == std::string_view::npos) { return ""; }
    const auto last = str.find_last_not_of(pattern);
    return str.substr(first, last - first + 1);
}

// Every (possibly negative) integer found in `text`, ignoring other characters
template <std::integral T>
[[nodiscard]] constexpr auto integers(const std::string_view text) -> std::vector<T> {
    const auto is_numeric = [](const char c) { return (c >= '0' and c <= '9') or c == '-'; };
    return text
         | std::views::chunk_by([&](const char a, const char b) {
               return is_numeric(a) == is_numeric(b) and b != '-';
           })
         | to_string_view
         | std::views::filter([](const std::string_view token) {
               const auto digits = token.starts_with('-') ? token.substr(1) : token;
               return not digits.empty() and digits.front() >= '0' and digits.front() <= '9';
           })
         | to_integer<T>
         | std::ranges::to<std::vector>();
}

// Decimal text of `value` (std::to_string is not constexpr)
template <std::integral T>
[[nodiscard]] constexpr auto number_text(const T value) -> std::string {
    auto text = std::string{};
    auto rest = value < 0 ? -static_cast<i64>(value) : static_cast<i64>(value);
    if (rest == 0) { text.push_back('0'); }
    while (rest != 0) {
        text.push_back(static_cast<char>('0' + (rest % 10)));
        rest /= 10;
    }
    if (value < 0) { text.push_back('-'); }
    std::ranges::reverse(text);
    return text;
}

} // namespace aoc
