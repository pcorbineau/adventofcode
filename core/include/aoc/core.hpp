#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <charconv>
#include <concepts>
#include <functional>
#include <memory>
#include <ranges>
#include <string_view>
#include <utility>

namespace aoc {
using Result = i64;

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

template <
    std::ranges::forward_range R,
    typename T>
[[nodiscard]] constexpr auto index_of(
    const R& rng,
    const T& value
) -> usize {
    const auto it = std::ranges::find(rng, value);
    return static_cast<usize>(std::ranges::distance(std::ranges::begin(rng), it));
}

template <typename T = Result>
[[nodiscard]] constexpr auto sum(std::ranges::input_range auto&& rng) -> T {
    return std::ranges::fold_left(
        std::forward<decltype(rng)>(rng),
        T{0},
        [](const T acc, const auto x) { return acc + static_cast<T>(x); }
    );
}

// Calls `step` until it returns true
template <std::invocable F>
constexpr auto repeat_until(F step) -> void {
    while (not std::invoke(step)) {}
}

template <typename T = Result>
[[nodiscard]] constexpr auto product(std::ranges::input_range auto&& rng) -> T {
    return std::ranges::fold_left(std::forward<decltype(rng)>(rng), T{1}, std::multiplies{});
}

} // namespace aoc
