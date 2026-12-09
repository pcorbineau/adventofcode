#pragma once
#include <aoc/core.hpp>
#include <aoc2025/inputs/day10.hpp>

#include <algorithm>
#include <bit>
#include <numeric>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2025::day10 {

struct Machine {
    u32                             lights; // bit i: light i must be on
    std::vector<std::vector<usize>> buttons;
    std::vector<Result>             joltages;
};

// Content of the first `open`...`close` group of `line`
[[nodiscard]] constexpr auto enclosed(
    const std::string_view line,
    const char             open,
    const char             close
) -> std::string_view {
    const auto first = line.find(open) + 1;
    return line.substr(first, line.find(close, first) - first);
}

[[nodiscard]] constexpr auto parse_machine(const std::string_view line) -> Machine {
    const auto diagram = enclosed(line, '[', ']');
    return {
        .lights = std::ranges::fold_left(
            diagram | std::views::reverse,
            u32{0},
            [](const u32 mask, const char light) { return (mask << 1U) | u32{light == '#'}; }
        ),
        .buttons
        = split(line, ' ')
        | std::views::filter([](const std::string_view token) { return token.front() == '('; })
        | std::views::transform([](const std::string_view token) {
              return split(enclosed(token, '(', ')'), ',')
                   | to_integer<usize>
                   | std::ranges::to<std::vector>();
          })
        | std::ranges::to<std::vector>(),
        .joltages = split(enclosed(line, '{', '}'), ',')
                  | to_integer<Result>
                  | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Machine> {
    return lines(input) | std::views::transform(parse_machine) | std::ranges::to<std::vector>();
}

// Pressing a button twice cancels out: try every subset of buttons
[[nodiscard]] constexpr auto fewest_presses_lights(const Machine& machine) -> Result {
    const auto toggles
        = machine.buttons
        | std::views::transform([](const auto& button) {
              return std::ranges::fold_left(button, u32{0}, [](const u32 mask, const usize light) {
                  return mask | (u32{1} << light);
              });
          })
        | std::ranges::to<std::vector>();
    return std::ranges::min(
        std::views::iota(u32{0}, u32{1} << toggles.size())
        | std::views::filter([&](const u32 pressed) {
              return std::ranges::fold_left(
                         std::views::iota(usize{0}, toggles.size()),
                         u32{0},
                         [&](const u32 lights, const usize button) {
                             return ((pressed >> button) & 1U) != 0 ? lights ^ toggles.at(button)
                                                                    : lights;
                         }
                     )
                  == machine.lights;
          })
        | std::views::transform([](const u32 pressed) { return Result{std::popcount(pressed)}; })
    );
}

// Augmented matrix of `counters x buttons` presses equations, in reduced row echelon form
struct Equations {
    std::vector<std::vector<Result>> rows;    // last column: joltage
    std::vector<usize>               pivots;  // pivot column of each non-zero row
    std::vector<usize>               free;    // columns without pivot
    std::vector<Result>              maximum; // presses of each button before exceeding a counter
};

[[nodiscard]] constexpr auto equations(const Machine& machine) -> Equations {
    const auto buttons = machine.buttons.size();
    auto       result  = Equations{
               .rows = std::views::iota(usize{0}, machine.joltages.size())
              | std::views::transform([&](const usize counter) {
                    auto row = machine.buttons
                             | std::views::transform([&](const auto& button) {
                                   return Result{std::ranges::contains(button, counter)};
                               })
                             | std::ranges::to<std::vector>();
                    row.push_back(machine.joltages.at(counter));
                    return row;
                })
              | std::ranges::to<std::vector>(),
               .pivots = {},
               .free   = {},
               .maximum
        = machine.buttons
        | std::views::transform([&](const auto& button) {
              return std::ranges::min(button | std::views::transform([&](const usize counter) {
                                          return machine.joltages.at(counter);
                                      }));
          })
        | std::ranges::to<std::vector>(),
    };
    auto& rows = result.rows;

    // Fraction-free Gauss-Jordan elimination
    std::ranges::for_each(std::views::iota(usize{0}, buttons), [&](const usize column) {
        const auto rank = result.pivots.size();
        const auto pivot
            = std::ranges::find_if(rows | std::views::drop(rank), [&](const auto& row) {
                  return row.at(column) != 0;
              });
        if (pivot == rows.end()) {
            result.free.push_back(column);
            return;
        }
        std::ranges::swap(*pivot, rows.at(rank));
        const auto& reference = rows.at(rank);
        std::ranges::for_each(std::views::iota(usize{0}, rows.size()), [&](const usize index) {
            auto&      row    = rows.at(index);
            const auto factor = row.at(column);
            if (index == rank or factor == 0) { return; }
            const auto scale = reference.at(column);
            std::ranges::transform(
                row,
                reference,
                row.begin(),
                [&](const Result value, const Result other) {
                    return (value * scale) - (other * factor);
                }
            );
            const auto divisor
                = std::ranges::fold_left(row, Result{0}, [](const Result a, const Result b) {
                      return std::gcd(a, b);
                  });
            if (divisor > 1) {
                std::ranges::transform(row, row.begin(), [&](const Result value) {
                    return value / divisor;
                });
            }
        });
        result.pivots.push_back(column);
    });
    return result;
}

// Depth-first search on the presses of the free buttons, pruning unreachable counters
// NOLINTBEGIN(misc-no-recursion)
struct FreePresses {
    Equations             system;
    std::vector<Result>   remaining; // joltage of each pivot row minus the free presses
    std::optional<Result> fewest;
    Result                scale;     // multiple of every pivot coefficient

    [[nodiscard]] constexpr auto pivot_rows() const {
        return std::views::iota(usize{0}, system.pivots.size());
    }

    [[nodiscard]] constexpr auto coefficient(const usize row) const -> Result {
        return system.rows.at(row).at(system.pivots.at(row));
    }

    // Lower bound of the total presses from `index`, times `scale`
    [[nodiscard]] constexpr auto scaled_bound(
        const usize  index,
        const Result pressed
    ) const -> Result {
        const auto pivots = sum(pivot_rows() | std::views::transform([&](const usize row) {
                                    return remaining.at(row) * (scale / coefficient(row));
                                }));
        const auto free   = sum(
            system.free | std::views::drop(index) | std::views::transform([&](const usize column) {
                const auto weight
                    = scale
                    - sum(pivot_rows() | std::views::transform([&](const usize row) {
                              return system.rows.at(row).at(column) * (scale / coefficient(row));
                          }));
                return std::min(Result{0}, weight) * system.maximum.at(column);
            })
        );
        return (pressed * scale) + pivots + free;
    }

    // Some pivot press stays negative whatever the free buttons from `index`
    [[nodiscard]] constexpr auto unreachable(const usize index) const -> bool {
        return std::ranges::any_of(pivot_rows(), [&](const usize row) {
            const auto sign  = coefficient(row) > 0 ? Result{1} : Result{-1};
            const auto least = sum(
                system.free
                | std::views::drop(index)
                | std::views::transform([&](const usize column) {
                      return std::min(Result{0}, sign * system.rows.at(row).at(column))
                           * system.maximum.at(column);
                  })
            );
            return sign * remaining.at(row) < least;
        });
    }

    constexpr auto search(
        const usize  index,
        const Result pressed
    ) -> void {
        if (unreachable(index) or (fewest and scaled_bound(index, pressed) >= *fewest * scale)) {
            return;
        }
        if (index == system.free.size()) {
            const auto valid = std::ranges::all_of(pivot_rows(), [&](const usize row) {
                return remaining.at(row) % coefficient(row) == 0;
            });
            if (not valid) { return; }
            const auto total = pressed + sum(pivot_rows() | std::views::transform([&](usize row) {
                                                 return remaining.at(row) / coefficient(row);
                                             }));
            fewest           = std::min(fewest.value_or(total), total);
            return;
        }
        const auto column = system.free.at(index);
        const auto shift  = [&](const Result presses) {
            std::ranges::for_each(pivot_rows(), [&](const usize row) {
                remaining.at(row) -= system.rows.at(row).at(column) * presses;
            });
        };
        const auto maximum = system.maximum.at(column);
        std::ranges::for_each(std::views::iota(Result{0}, maximum + 1), [&](const Result count) {
            search(index + 1, pressed + count);
            shift(1);
        });
        shift(-(maximum + 1));
    }
};
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto fewest_presses_joltages(const Machine& machine) -> Result {
    const auto system = equations(machine);
    auto       search = FreePresses{
              .system = system,
              .remaining
        = std::views::iota(usize{0}, system.pivots.size())
        | std::views::transform([&](const usize row) { return system.rows.at(row).back(); })
        | std::ranges::to<std::vector>(),
              .fewest = std::nullopt,
              .scale  = std::ranges::fold_left(
            std::views::iota(usize{0}, system.pivots.size()),
            Result{1},
            [&](const Result acc, const usize row) {
                return std::lcm(acc, system.rows.at(row).at(system.pivots.at(row)));
            }
        ),
    };
    search.search(0, 0);
    return search.fewest.value_or(0);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(parse_input(input) | std::views::transform(fewest_presses_lights));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(parse_input(input) | std::views::transform(fewest_presses_joltages));
}

namespace tests {
inline constexpr auto input              = R"([.##.] (3) (1,3) (2) (2,3) (0,2) (0,1) {3,5,4,7}
[...#.] (0,2,3,4) (2,3) (0,4) (0,1,2) (1,2,3,4) {7,5,12,7,2}
[.###.#] (0,1,2,3,4) (0,3,4) (0,1,2,4,5) (1,2) {10,11,11,5,10,5}
)";
inline constexpr auto expected_result_p1 = Result{7};
inline constexpr auto expected_result_p2 = Result{33};

inline constexpr auto puzzle_expected_p1 = Result{571};
inline constexpr auto puzzle_expected_p2 = Result{20869};
} // namespace tests

} // namespace aoc::y2025::day10
