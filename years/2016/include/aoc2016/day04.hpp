#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2016/inputs/day04.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2016::day04 {

struct Room {
    std::string_view name;
    i64              sector;
    std::string_view checksum;
};

[[nodiscard]] constexpr auto parse_room(const std::string_view line) -> Room {
    const auto dash = line.rfind('-');
    const auto open = line.find('[');
    return {
        .name     = line.substr(0, dash),
        .sector   = parse_integer<i64>(line.substr(dash + 1)),
        .checksum = line.substr(open + 1, 5),
    };
}

[[nodiscard]] constexpr auto is_real(const Room& room) -> bool {
    auto counts = std::array<i64, 26>{};
    std::ranges::for_each(
        room.name | std::views::filter([](const char c) { return c != '-'; }),
        [&](const char c) { ++counts.at(static_cast<usize>(c - 'a')); }
    );
    auto letters
        = std::views::iota('a', static_cast<char>('z' + 1)) | std::ranges::to<std::string>();
    std::ranges::sort(letters, {}, [&](const char c) {
        return std::pair{-counts.at(static_cast<usize>(c - 'a')), c};
    });
    return std::string_view{letters}.starts_with(room.checksum);
}

[[nodiscard]] constexpr auto real_rooms(const std::string_view input) -> std::vector<Room> {
    return lines(input)
         | std::views::transform(parse_room)
         | std::views::filter(is_real)
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto decrypt(const Room& room) -> std::string {
    return room.name
         | std::views::transform([&](const char c) {
               return c == '-' ? ' ' : static_cast<char>('a' + ((c - 'a' + room.sector) % 26));
           })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(real_rooms(input) | std::views::transform(&Room::sector));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto rooms = real_rooms(input);
    return std::ranges::find(rooms, "northpole object storage", decrypt)->sector;
}

namespace tests {
inline constexpr auto input              = R"(aaaaa-bbb-z-y-x-123[abxyz]
a-b-c-d-e-f-g-h-987[abcde]
not-a-real-room-404[oarel]
totally-real-room-200[decoy]
)";
inline constexpr auto expected_result_p1 = Result{1514};

inline constexpr auto encrypted_room = "qzmt-zixmtkozy-ivhz-343[aaaaa]";
inline constexpr auto decrypted_room = std::string_view{"very encrypted name"};

inline constexpr auto puzzle_expected_p1 = Result{137896};
inline constexpr auto puzzle_expected_p2 = Result{501};
} // namespace tests

} // namespace aoc::y2016::day04
