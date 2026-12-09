#pragma once
#include <aoc/core.hpp>
#include <aoc/paragraphs.hpp>
#include <aoc2020/inputs/day22.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2020::day22 {

// One card per character, top first
using Deck = std::string;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Deck> {
    return paragraphs(input)
         | std::views::transform([](const std::string_view block) {
               return lines(block)
                    | std::views::drop(1)
                    | to_integer<char>
                    | std::ranges::to<Deck>();
           })
         | std::ranges::to<std::vector>();
}

struct Outcome {
    bool player1_wins;
    Deck deck;
};

// NOLINTBEGIN(misc-no-recursion)
// Plays a game; recursive combat plays subgames and stops repeated rounds
[[nodiscard]] constexpr auto play(
    Deck       deck1,
    Deck       deck2,
    const bool recursive
) -> Outcome {
    auto seen               = std::vector<std::string>{};
    auto loop               = false;
    // A ranges loop rather than repeat_until: the recursion must not go through core
    std::ignore             = std::ranges::find_if(std::views::iota(0), [&](int) {
        if (deck1.empty() or deck2.empty()) { return true; }
        if (recursive) {
            auto state = deck1 + '|' + deck2;
            if (std::ranges::contains(seen, state)) {
                loop = true;
                return true;
            }
            seen.push_back(std::move(state));
        }
        const auto card1 = deck1.front();
        const auto card2 = deck2.front();
        deck1.erase(0, 1);
        deck2.erase(0, 1);
        const auto subgame
            = recursive and std::ssize(deck1) >= card1 and std::ssize(deck2) >= card2;
        auto player1_wins = card1 > card2;
        if (subgame) {
            const auto sub1 = deck1.substr(0, static_cast<usize>(card1));
            const auto sub2 = deck2.substr(0, static_cast<usize>(card2));
            // Player 1 cannot lose a subgame holding its highest card
            player1_wins    = std::ranges::max(sub1) > std::ranges::max(sub2)
                        or play(sub1, sub2, true).player1_wins;
        }
        if (player1_wins) {
            deck1 += {card1, card2};
        } else {
            deck2 += {card2, card1};
        }
        return false;
    });
    const auto player1_wins = loop or deck2.empty();
    return {.player1_wins = player1_wins, .deck = player1_wins ? deck1 : deck2};
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto score(const Deck& deck) -> Result {
    return sum(
        std::views::zip_transform(
            [](const char card, const Result rank) { return card * rank; },
            deck,
            std::views::iota(Result{1}, std::ssize(deck) + 1) | std::views::reverse
        )
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto decks = parse_input(input);
    return score(play(decks.at(0), decks.at(1), false).deck);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto decks = parse_input(input);
    return score(play(decks.at(0), decks.at(1), true).deck);
}

namespace tests {
inline constexpr auto input              = R"(Player 1:
9
2
6
3
1

Player 2:
5
8
4
7
10
)";
inline constexpr auto expected_result_p1 = Result{306};
inline constexpr auto expected_result_p2 = Result{291};

inline constexpr auto puzzle_expected_p1 = Result{35370};
inline constexpr auto puzzle_expected_p2 = Result{36246};
} // namespace tests

} // namespace aoc::y2020::day22
