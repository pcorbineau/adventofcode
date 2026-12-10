#pragma once
#include <aoc/core.hpp>
#include <aoc/md5.hpp>
#include <aoc/number_text.hpp>
#include <aoc/parallel_map.hpp>
#include <aoc2016/inputs/day14.hpp>

#include <algorithm>
#include <array>
#include <iterator>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2016::day14 {

inline constexpr auto keys_needed = isize{64};
inline constexpr auto window      = usize{1000};
inline constexpr auto batch_size  = usize{2048};

[[nodiscard]] constexpr auto to_hex(const Md5Digest& digest) -> std::array<
    char,
    32> {
    auto hex = std::array<char, 32>{};
    std::ranges::copy(
        std::views::iota(usize{0}, hex.size())
            | std::views::transform([&](const usize index) { return hex_digit(digest, index); }),
        hex.begin()
    );
    return hex;
}

// What matters in a hash: its first tripled digit and the set of quintupled ones
struct Runs {
    std::optional<usize> triple;
    u16                  quintuples{};
};

[[nodiscard]] constexpr auto runs(
    const std::array<
        char,
        32>& hex
) -> Runs {
    const auto digit
        = [](const char c) { return static_cast<usize>(c <= '9' ? c - '0' : c - 'a' + 10); };
    const auto triples
        = std::string_view{hex.data(), hex.size()} | std::views::slide(3) | to_string_view;
    const auto first = std::ranges::find_if(triples, [](const auto run) {
        return run.at(0) == run.at(1) and run.at(1) == run.at(2);
    });
    auto       quintuples
        = std::string_view{hex.data(), hex.size()}
        | std::views::slide(5)
        | to_string_view
        | std::views::filter([](const auto run) {
              return std::ranges::all_of(run, [&](const char c) { return c == run.at(0); });
          });
    return {
        .triple = first == triples.end() ? std::nullopt : std::optional{digit((*first).at(0))},
        .quintuples
        = std::ranges::fold_left(quintuples, u16{0}, [&](const u16 set, const auto run) {
              return static_cast<u16>(set | (1U << digit(run.at(0))));
          }),
    };
}

[[nodiscard]] constexpr auto stretched_hash(
    const std::string& key,
    const i64          stretch
)
    -> std::array<
        char,
        32> {
    auto hex = to_hex(md5(key));
    std::ranges::for_each(std::views::iota(i64{0}, stretch), [&](i64) {
        hex = to_hex(md5({hex.data(), hex.size()}));
    });
    return hex;
}

[[nodiscard]] constexpr auto is_key(
    const std::vector<Runs>& hashes,
    const usize              index
) -> bool {
    const auto triple = hashes.at(index).triple;
    return triple.has_value()
       and std::ranges::any_of(
               hashes | std::views::drop(index + 1) | std::views::take(window),
               [&](const Runs& next) { return ((u32{next.quintuples} >> *triple) & 1U) != 0; }
       );
}

// Index producing the 64th key, hashing each index `stretch` extra times
[[nodiscard]] constexpr auto last_key_index(
    const std::string_view salt,
    const i64              stretch
) -> Result {
    auto  hashes  = std::vector<Runs>{};
    auto  keys    = std::vector<usize>{};
    // Indices below `checked` had their whole window known
    usize checked = 0;
    repeat_until([&] {
        const auto start = hashes.size();
        std::ranges::copy(
            parallel_map(
                batch_size,
                [&](const usize offset) {
                    return runs(
                        stretched_hash(std::string{salt} + number_text(start + offset), stretch)
                    );
                }
            ),
            std::back_inserter(hashes)
        );
        std::ranges::copy(
            std::views::iota(checked, hashes.size() - window)
                | std::views::filter([&](const usize index) { return is_key(hashes, index); })
                | std::views::take(keys_needed - std::ssize(keys)),
            std::back_inserter(keys)
        );
        checked = hashes.size() - window;
        return std::ssize(keys) == keys_needed;
    });
    return static_cast<Result>(keys.back());
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return last_key_index(strip(input), 0);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return last_key_index(strip(input), 2016);
}

namespace tests {
inline constexpr auto input              = "abc";
inline constexpr auto expected_result_p1 = Result{22728};
inline constexpr auto expected_result_p2 = Result{22551};

inline constexpr auto puzzle_expected_p1 = Result{18626};
inline constexpr auto puzzle_expected_p2 = Result{20092};
} // namespace tests

} // namespace aoc::y2016::day14
