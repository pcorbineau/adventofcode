#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day09.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2024::day09 {

inline constexpr auto free_block = Result{-1};

struct Span {
    Result position;
    Result length;
    Result id; // free_block for free space
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Span> {
    auto position = Result{0};
    return std::views::enumerate(strip(input))
         | std::views::transform([&](const auto& entry) {
               const auto [index, digit] = entry;
               const auto span           = Span{
                             .position = position,
                             .length   = digit - '0',
                             .id       = index % 2 == 0 ? index / 2 : free_block,
               };
               position += span.length;
               return span;
           })
         | std::ranges::to<std::vector>();
}

// Sum of position * id over the blocks of `file`
[[nodiscard]] constexpr auto checksum(const Span& file) -> Result {
    return file.id * ((file.length * file.position) + (file.length * (file.length - 1) / 2));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto spans  = parse_input(input);
    auto       blocks = spans
                | std::views::transform([](const Span& span) {
                      return std::views::repeat(span.id, span.length);
                  })
                | std::views::join
                | std::ranges::to<std::vector>();
    const auto frees = std::views::iota(usize{0}, blocks.size())
                     | std::views::filter([&](const usize i) { return blocks.at(i) == free_block; })
                     | std::ranges::to<std::vector>();
    const auto files = std::views::iota(usize{0}, blocks.size())
                     | std::views::reverse
                     | std::views::filter([&](const usize i) { return blocks.at(i) != free_block; })
                     | std::ranges::to<std::vector>();
    std::ranges::for_each(
        std::views::zip(frees, files) | std::views::take_while([](const auto& pair) {
            return std::get<0>(pair) < std::get<1>(pair);
        }),
        [&](const auto& pair) {
            std::ranges::swap(blocks.at(std::get<0>(pair)), blocks.at(std::get<1>(pair)));
        }
    );
    return sum(std::views::enumerate(blocks) | std::views::transform([](const auto& entry) {
                   const auto [position, id] = entry;
                   return id == free_block ? 0 : position * id;
               }));
}

// Free spans positions by length (min-heaps); a used span gives back its remainder
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto spans = parse_input(input);
    auto heaps = std::array<std::vector<Result>, 10>{};
    std::ranges::for_each(spans, [&](const Span& span) {
        if (span.id == free_block) {
            heaps.at(static_cast<usize>(span.length)).push_back(span.position);
        }
    });
    std::ranges::for_each(heaps, [](auto& heap) { std::ranges::make_heap(heap, std::greater{}); });
    auto files = spans
               | std::views::filter([](const Span& span) { return span.id != free_block; })
               | std::views::reverse
               | std::ranges::to<std::vector>();
    std::ranges::for_each(files, [&](Span& file) {
        auto lengths = std::views::iota(file.length, Result{10})
                     | std::views::filter([&](const Result length) {
                           const auto& heap = heaps.at(static_cast<usize>(length));
                           return not heap.empty() and heap.front() < file.position;
                       });
        if (std::ranges::empty(lengths)) { return; }
        const auto best = std::ranges::min(lengths, {}, [&](const Result length) {
            return heaps.at(static_cast<usize>(length)).front();
        });
        auto&      heap = heaps.at(static_cast<usize>(best));
        std::ranges::pop_heap(heap, std::greater{});
        file.position = heap.back();
        heap.pop_back();
        if (best > file.length) {
            auto& rest = heaps.at(static_cast<usize>(best - file.length));
            rest.push_back(file.position + file.length);
            std::ranges::push_heap(rest, std::greater{});
        }
    });
    return sum(files | std::views::transform(checksum));
}

namespace tests {
inline constexpr auto input              = "2333133121414131402\n";
inline constexpr auto expected_result_p1 = Result{1928};
inline constexpr auto expected_result_p2 = Result{2858};

inline constexpr auto puzzle_expected_p1 = Result{6320029754031};
inline constexpr auto puzzle_expected_p2 = Result{6347435485773};
} // namespace tests

} // namespace aoc::y2024::day09
