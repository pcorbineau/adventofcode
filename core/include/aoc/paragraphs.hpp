#pragma once

#include <aoc/core.hpp>

#include <ranges>
#include <string_view>

namespace aoc {

// Non-empty blocks of `input` separated by blank lines
[[nodiscard]] constexpr auto paragraphs(const std::string_view input) {
    return input | std::views::split(std::string_view{"\n\n"}) | to_string_view | remove_empty;
}

} // namespace aoc
