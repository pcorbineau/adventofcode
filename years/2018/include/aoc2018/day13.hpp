#pragma once
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day13.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2018::day13 {

using Position = Point<isize>;

struct Cart {
    Position position;
    Position direction;
    usize    turns;
    bool     crashed;
};

struct Mine {
    std::vector<std::string_view> tracks;
    std::vector<Cart>             carts;
};

inline constexpr std::string_view cart_symbols = "^>v<";

// clang-format off
inline constexpr auto cart_directions = std::to_array<Position>({
    {.x = 0, .y = -1}, {.x = 1, .y = 0}, {.x = 0, .y = 1}, {.x = -1, .y = 0},
});
// clang-format on

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Mine {
    const auto tracks = lines(input) | std::ranges::to<std::vector>();
    const auto carts
        = std::views::iota(isize{0}, std::ssize(tracks))
        | std::views::transform([&](const isize y) {
              return std::views::iota(isize{0}, std::ssize(tracks.at(static_cast<usize>(y))))
                   | std::views::filter([&, y](const isize x) {
                         return cart_symbols.contains(
                             tracks.at(static_cast<usize>(y)).at(static_cast<usize>(x))
                         );
                     })
                   | std::views::transform([&, y](const isize x) {
                         const auto symbol
                             = tracks.at(static_cast<usize>(y)).at(static_cast<usize>(x));
                         return Cart{
                             .position  = {.x = x, .y = y},
                             .direction = cart_directions.at(index_of(cart_symbols, symbol)),
                             .turns     = 0,
                             .crashed   = false,
                         };
                     });
          })
        | std::views::join
        | std::ranges::to<std::vector>();
    return {.tracks = tracks, .carts = carts};
}

constexpr auto move(
    const Mine& mine,
    Cart&       cart
) -> void {
    cart.position     = cart.position + cart.direction;
    const auto [x, y] = cart.direction;
    switch (
        mine.tracks.at(static_cast<usize>(cart.position.y)).at(static_cast<usize>(cart.position.x))
    ) {
    case '/':  cart.direction = {.x = -y, .y = -x}; break;
    case '\\': cart.direction = {.x = y, .y = x}; break;
    case '+':
        // Left, straight, right in turn
        if (cart.turns % 3 == 0) { cart.direction = {.x = y, .y = -x}; }
        if (cart.turns % 3 == 2) { cart.direction = {.x = -y, .y = x}; }
        ++cart.turns;
        break;
    default: break;
    }
}

struct Crashes {
    Position first;
    Position survivor; // last cart left
};

[[nodiscard]] constexpr auto simulate(const std::string_view input) -> Crashes {
    auto mine  = parse_input(input);
    auto first = std::optional<Position>{};
    repeat_until([&] {
        std::ranges::sort(mine.carts, {}, [](const Cart& cart) {
            return std::pair{cart.position.y, cart.position.x};
        });
        std::ranges::for_each(mine.carts, [&](Cart& cart) {
            if (cart.crashed) { return; }
            move(mine, cart);
            std::ranges::for_each(mine.carts, [&](Cart& other) {
                if (&other == &cart or other.crashed or other.position != cart.position) { return; }
                other.crashed = true;
                cart.crashed  = true;
                first         = first.value_or(cart.position);
            });
        });
        std::erase_if(mine.carts, [](const Cart& cart) { return cart.crashed; });
        return mine.carts.size() <= 1;
    });
    return {
        .first    = first.value_or(Position{}),
        .survivor = mine.carts.empty() ? Position{} : mine.carts.front().position,
    };
}

[[nodiscard]] constexpr auto text(const Position position) -> std::string {
    return number_text(position.x) + "," + number_text(position.y);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return text(simulate(input).first);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return text(simulate(input).survivor);
}

namespace tests {
inline constexpr auto input              = R"(/->-\
|   |  /----\
| /-+--+-\  |
| | |  | v  |
\-+-/  \-+--/
  \------/
)";
inline constexpr auto input_p2           = R"(/>-<\
|   |
| /<+-\
| | | v
\>+</ |
  |   ^
  \<->/
)";
inline constexpr auto expected_result_p1 = std::string_view{"7,3"};
inline constexpr auto expected_result_p2 = std::string_view{"6,4"};

inline constexpr auto puzzle_expected_p1 = std::string_view{"113,136"};
inline constexpr auto puzzle_expected_p2 = std::string_view{"114,136"};
} // namespace tests

} // namespace aoc::y2018::day13
