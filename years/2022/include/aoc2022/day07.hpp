#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day07.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day07 {

inline constexpr auto small_directory = Result{100'000};
inline constexpr auto disk_space      = Result{70'000'000};
inline constexpr auto needed_space    = Result{30'000'000};

// Total size of each directory, root first (each directory is visited once)
[[nodiscard]] constexpr auto directory_sizes(const std::string_view input) -> std::vector<Result> {
    auto sizes = std::vector<Result>{};
    auto path  = std::vector<usize>{};
    std::ranges::for_each(lines(input), [&](const std::string_view line) {
        if (line == "$ cd ..") {
            path.pop_back();
        } else if (line.starts_with("$ cd")) {
            path.push_back(sizes.size());
            sizes.push_back(0);
        } else {
            // 0 for "$ ls" and "dir ..."
            const auto size = parse_integer<Result>(line);
            std::ranges::for_each(path, [&](const usize directory) {
                sizes.at(directory) += size;
            });
        }
    });
    return sizes;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(directory_sizes(input) | std::views::filter([](const Result size) {
                   return size <= small_directory;
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto sizes   = directory_sizes(input);
    const auto missing = needed_space - (disk_space - sizes.front());
    return std::ranges::min(sizes | std::views::filter([missing](const Result size) {
                                return size >= missing;
                            }));
}

namespace tests {
inline constexpr auto input              = R"($ cd /
$ ls
dir a
14848514 b.txt
8504156 c.dat
dir d
$ cd a
$ ls
dir e
29116 f
2557 g
62596 h.lst
$ cd e
$ ls
584 i
$ cd ..
$ cd ..
$ cd d
$ ls
4060174 j
8033020 d.log
5626152 d.ext
7214296 k
)";
inline constexpr auto expected_result_p1 = Result{95437};
inline constexpr auto expected_result_p2 = Result{24933642};

inline constexpr auto puzzle_expected_p1 = Result{1447046};
inline constexpr auto puzzle_expected_p2 = Result{578710};
} // namespace tests

} // namespace aoc::y2022::day07
