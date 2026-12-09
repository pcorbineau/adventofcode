#pragma once
#include <aoc/core.hpp>
#include <aoc/md5_digest.hpp>
#include <aoc/parallel_map.hpp>
#include <aoc2016/inputs/day05.hpp>

#include <algorithm>
#include <charconv>
#include <iterator>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2016::day05 {

inline constexpr auto password_size = usize{8};
inline constexpr auto batch_size    = usize{1} << 16;

[[nodiscard]] constexpr auto starts_with_five_zeroes(const Md5Digest& digest) -> bool {
    return digest[0] == 0 and digest[1] == 0 and digest[2] < 0x10;
}

// Hashes of `door` + index starting with five zeroes, in index order, until `done(hashes)`
template <typename Done>
[[nodiscard]] constexpr auto interesting_hashes(
    const std::string_view door,
    const Done&            done
) -> std::vector<Md5Digest> {
    auto  hashes = std::vector<Md5Digest>{};
    usize start  = 0;
    repeat_until([&] {
        const auto batch = parallel_map(batch_size, [&](const usize offset) {
            auto key = std::string(door.size() + 20, '\0');
            std::ranges::copy(door, key.begin());
            const auto end
                = std::to_chars(key.data() + door.size(), key.data() + key.size(), start + offset)
                      .ptr;
            const auto digest = md5({key.data(), end});
            return starts_with_five_zeroes(digest) ? std::optional{digest} : std::nullopt;
        });
        std::ranges::copy(
            batch | std::views::filter([](const auto& digest) {
                return digest.has_value();
            }) | std::views::transform([](const auto& digest) { return *digest; }),
            std::back_inserter(hashes)
        );
        start += batch_size;
        return done(hashes);
    });
    return hashes;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    const auto hashes = interesting_hashes(strip(input), [](const std::vector<Md5Digest>& found) {
        return found.size() >= password_size;
    });
    return hashes
         | std::views::take(password_size)
         | std::views::transform([](const Md5Digest& digest) { return hex_digit(digest, 5); })
         | std::ranges::to<std::string>();
}

// The sixth digit is the position, the seventh the character; first one per position wins
[[nodiscard]] constexpr auto fill_password(const std::vector<Md5Digest>& hashes) -> std::string {
    return std::ranges::fold_left(
        hashes,
        std::string(password_size, '_'),
        [](std::string password, const Md5Digest& digest) {
            const auto position = static_cast<usize>(hex_digit(digest, 5) - '0');
            if (position < password_size and password.at(position) == '_') {
                password.at(position) = hex_digit(digest, 6);
            }
            return password;
        }
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return fill_password(interesting_hashes(strip(input), [](const std::vector<Md5Digest>& found) {
        return not fill_password(found).contains('_');
    }));
}

namespace tests {
inline constexpr auto input              = "abc";
inline constexpr auto expected_result_p1 = std::string_view{"18f47a30"};
inline constexpr auto expected_result_p2 = std::string_view{"05ace8e3"};

inline constexpr auto puzzle_expected_p1 = std::string_view{"c6697b55"};
inline constexpr auto puzzle_expected_p2 = std::string_view{"8c35d1ab"};
} // namespace tests

} // namespace aoc::y2016::day05
