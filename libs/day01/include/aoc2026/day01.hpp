#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/map.hpp>

#include <ranges>
#include <string_view>
#include <vector>

namespace aoc2026 {

namespace day01 {

constexpr auto parse_input(std::string_view input) -> std::vector<int> {
  return input              //
       | split_lines        //
       | remove_empty_lines //
       | to_integer<int>    //
       | std::ranges::to<std::vector>();
}

constexpr auto common(std::string_view input, auto &&comparator) -> Result {
  auto data = parse_input(input);
  std::ranges::sort(data);
  auto counts = data                                     //
              | std::views::chunk_by(std::equal_to{})    //
              | std::views::transform([](auto &&group) { //
                  return std::pair{group.front(),
                                   static_cast<int>(std::ranges::size(group))};
                }) //
              | std::ranges::to<std::vector>();

  // keep only the 3 most frequent values
  std::ranges::sort(counts, comparator, &std::pair<int, int>::second);
  return std::ranges::fold_left(counts | std::views::take(3) | std::views::keys,
                                1, std::multiplies{});
}

constexpr auto part1(std::string_view input) -> Result {
  return common(input, std::ranges::greater{});
}
constexpr auto part2(std::string_view input) -> Result {
  return common(input, std::ranges::less{});
}

namespace tests {
static constexpr auto input = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)";
static constexpr auto expected_result_p1 = 76 * 57 * 43;
static constexpr auto expected_result_p2 = 45 * 78 * 55;
static_assert(part1(input) == expected_result_p1);
static_assert(part2(input) == expected_result_p2);
} // namespace tests

} // namespace day01

} // namespace aoc2026
