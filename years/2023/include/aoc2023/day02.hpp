#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day02.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>

namespace aoc::y2023::day02 {

// Fewest cubes of each colour needed by a game
struct Cubes {
    Result red;
    Result green;
    Result blue;
};

struct Game {
    Result id;
    Cubes  needed;
};

[[nodiscard]] constexpr auto parse_game(const std::string_view line) -> Game {
    const auto colon = line.find(':');
    return {
        .id     = parse_integer<Result>(line.substr(std::string_view{"Game "}.size())),
        .needed = std::ranges::fold_left(
            split(line.substr(colon + 1), ' ') | std::views::chunk(2),
            Cubes{},
            [](Cubes cubes, const auto& draw) {
                const auto count  = parse_integer<Result>(*std::ranges::begin(draw));
                auto&      colour = [&] -> Result& {
                    switch ((*std::ranges::next(std::ranges::begin(draw))).front()) {
                    case 'r': return cubes.red;
                    case 'g': return cubes.green;
                    default:  return cubes.blue;
                    }
                }();
                colour = std::max(colour, count);
                return cubes;
            }
        ),
    };
}

[[nodiscard]] constexpr auto games(const std::string_view input) {
    return lines(input) | std::views::transform(parse_game);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(
        games(input)
        | std::views::filter([](const Game& game) {
              return game.needed.red <= 12 and game.needed.green <= 13 and game.needed.blue <= 14;
          })
        | std::views::transform([](const Game& game) { return game.id; })
    );
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(games(input) | std::views::transform([](const Game& game) {
                   return game.needed.red * game.needed.green * game.needed.blue;
               }));
}

namespace tests {
inline constexpr auto input = R"(Game 1: 3 blue, 4 red; 1 red, 2 green, 6 blue; 2 green
Game 2: 1 blue, 2 green; 3 green, 4 blue, 1 red; 1 green, 1 blue
Game 3: 8 green, 6 blue, 20 red; 5 blue, 4 red, 13 green; 5 green, 1 red
Game 4: 1 green, 3 red, 6 blue; 3 green, 6 red; 3 green, 15 blue, 14 red
Game 5: 6 red, 1 blue, 3 green; 2 blue, 1 red, 2 green
)";
inline constexpr auto expected_result_p1 = Result{8};
inline constexpr auto expected_result_p2 = Result{2286};

inline constexpr auto puzzle_expected_p1 = Result{2162};
inline constexpr auto puzzle_expected_p2 = Result{72513};
} // namespace tests

} // namespace aoc::y2023::day02
