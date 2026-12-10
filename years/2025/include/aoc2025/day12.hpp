#pragma once
#include <aoc/point.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2025/inputs/day12.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2025::day12 {

// Constexpr set of `u64` words sequences, hashed into growing buckets
class WordsSet {
  public:
    using Key = std::vector<u64>;

    // False when already present
    constexpr auto insert(Key key) -> bool {
        if (contains(key)) { return false; }
        if (size_ >= buckets_.size()) { rehash(buckets_.size() * 2); }
        bucket_of(key).push_back(std::move(key));
        ++size_;
        return true;
    }

    [[nodiscard]] constexpr auto contains(const Key& key) const -> bool {
        const auto& bucket = buckets_.at(index_of(key));
        return std::ranges::find(bucket, key) != bucket.end();
    }

  private:
    std::vector<std::vector<Key>> buckets_ = std::vector<std::vector<Key>>(64);
    usize                         size_    = 0;

    [[nodiscard]] constexpr auto index_of(const Key& key) const noexcept -> usize {
        // FNV-1a 64-bit: offset basis and prime 2^40 + 2^8 + 0xb3
        constexpr auto offset_basis = u64{0xcbf29ce484222325};
        constexpr auto prime        = (u64{1} << 40U) + (u64{1} << 8U) + 0xb3;
        auto hash  = std::ranges::fold_left(key, offset_basis, [](const u64 acc, const u64 word) {
            return (acc ^ word) * prime;
        });
        // FNV mixes high bits best: fold them into the low ones the modulo keeps
        hash      ^= hash >> 29U;
        return static_cast<usize>(hash % buckets_.size());
    }

    [[nodiscard]] constexpr auto bucket_of(const Key& key) -> std::vector<Key>& {
        return buckets_.at(index_of(key));
    }

    constexpr auto rehash(const usize count) -> void {
        auto old = std::exchange(buckets_, std::vector<std::vector<Key>>(count));
        std::ranges::for_each(old | std::views::join, [&](Key& key) {
            bucket_of(key).push_back(std::move(key));
        });
    }
};

using Cell = Point<isize>;

// Cells of one orientation of a present, row-major, the first one at the origin
using Orientation = std::vector<Cell>;

struct Present {
    std::vector<Orientation> orientations;

    [[nodiscard]] constexpr auto area() const -> Result { return std::ssize(orientations.front()); }
};

struct Region {
    isize               width;
    isize               height;
    std::vector<Result> quantities; // per present
};

struct Farm {
    std::vector<Present> presents;
    std::vector<Region>  regions;
};

[[nodiscard]] constexpr auto row_major(const Cell cell) noexcept -> std::pair<
    isize,
    isize> {
    return {cell.y, cell.x};
}

[[nodiscard]] constexpr auto normalized(Orientation cells) -> Orientation {
    std::ranges::sort(cells, {}, row_major);
    const auto origin = cells.front();
    std::ranges::transform(cells, cells.begin(), [&](const Cell cell) { return cell - origin; });
    return cells;
}

// The 8 rotations and reflections, without duplicates
[[nodiscard]] constexpr auto orientations(const Orientation& cells) -> std::vector<Orientation> {
    auto result = std::views::iota(0, 8)
                | std::views::transform([&](const int transform) {
                      return normalized(
                          cells
                          | std::views::transform([transform](const Cell cell) {
                                const auto flipped
                                    = transform >= 4 ? Cell{.x = -cell.x, .y = cell.y} : cell;
                                return std::ranges::fold_left(
                                    std::views::iota(0, transform % 4),
                                    flipped,
                                    [](const Cell turned, int) {
                                        return Cell{.x = -turned.y, .y = turned.x};
                                    }
                                );
                            })
                          | std::ranges::to<std::vector>()
                      );
                  })
                | std::ranges::to<std::vector>();
    std::ranges::sort(result);
    const auto duplicates = std::ranges::unique(result);
    result.erase(duplicates.begin(), duplicates.end());
    return result;
}

[[nodiscard]] constexpr auto parse_present(const std::string_view block) -> Present {
    const auto rows = lines(block) | std::views::drop(1) | std::ranges::to<std::vector>();
    return {
        .orientations = orientations(
            std::views::cartesian_product(
                std::views::iota(isize{0}, std::ssize(rows)),
                std::views::iota(isize{0}, std::ssize(rows.front()))
            )
            | std::views::filter([&](const auto& yx) {
                  const auto [y, x] = yx;
                  return rows.at(static_cast<usize>(y)).at(static_cast<usize>(x)) == '#';
              })
            | std::views::transform([](const auto& yx) {
                  const auto [y, x] = yx;
                  return Cell{.x = x, .y = y};
              })
            | std::ranges::to<std::vector>()
        ),
    };
}

[[nodiscard]] constexpr auto parse_region(const std::string_view line) -> Region {
    const auto cross = line.find('x');
    const auto colon = line.find(':');
    return {
        .width  = parse_integer<isize>(line.substr(0, cross)),
        .height = parse_integer<isize>(line.substr(cross + 1)),
        .quantities
        = split(line.substr(colon + 1), ' ') | to_integer<Result> | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Farm {
    // Presents are the blocks starting with "<index>:", the last block lists the regions
    const auto blocks = input
                      | std::views::split(std::string_view{"\n\n"})
                      | to_string_view
                      | std::ranges::to<std::vector>();
    return {
        .presents = blocks
                  | std::views::take(blocks.size() - 1)
                  | std::views::transform(parse_present)
                  | std::ranges::to<std::vector>(),
        .regions = lines(blocks.back())
                 | std::views::transform(parse_region)
                 | std::ranges::to<std::vector>(),
    };
}

// Backtracking on the first free cell: covered by a present, or left empty
// NOLINTBEGIN(misc-no-recursion)
struct Packing {
    std::span<const Present> presents;
    isize                    width;
    isize                    height;
    std::vector<bool>        occupied;
    std::vector<Result>      quantities; // presents left
    Result                   spare;      // cells that can still be left empty
    WordsSet                 failed{};   // states known not to pack

    // Cells after `free_cell` a present anchored there or before can reach
    [[nodiscard]] constexpr auto state(const isize free_cell) const -> WordsSet::Key {
        auto key = WordsSet::Key{static_cast<u64>(free_cell), static_cast<u64>(spare)};
        key.append_range(quantities | std::views::transform([](Result q) {
                             return static_cast<u64>(q);
                         }));
        const auto window = std::ranges::subrange(
            occupied.begin() + free_cell,
            occupied.begin() + std::min(std::ssize(occupied), free_cell + (2 * width) + 3)
        );
        key.append_range(window | std::views::chunk(64) | std::views::transform([](auto bits) {
                             return std::ranges::fold_left(bits, u64{0}, [](u64 acc, bool bit) {
                                 return (acc << 1U) | static_cast<u64>(bit);
                             });
                         }));
        return key;
    }

    // Packs the presents left from `cell`
    [[nodiscard]] constexpr auto pack(const isize cell) -> bool {
        if (std::ranges::all_of(quantities, [](const Result quantity) { return quantity == 0; })) {
            return true;
        }
        const auto first_free = std::ranges::find(occupied.begin() + cell, occupied.end(), false);
        if (first_free == occupied.end()) { return false; }
        const auto free_cell = static_cast<isize>(first_free - occupied.begin());
        auto       key       = state(free_cell);
        if (failed.contains(key)) { return false; }
        const auto anchor = Cell{.x = free_cell % width, .y = free_cell / width};
        const auto index  = [&](const Cell offset) {
            return static_cast<usize>(((anchor.y + offset.y) * width) + anchor.x + offset.x);
        };
        const auto fits_at = [&](const Orientation& orientation) {
            return std::ranges::all_of(orientation, [&](const Cell offset) {
                const auto x = anchor.x + offset.x;
                const auto y = anchor.y + offset.y;
                return x >= 0 and x < width and y < height and not occupied.at(index(offset));
            });
        };
        const auto mark = [&](const Orientation& orientation, const bool value) {
            std::ranges::for_each(orientation, [&](const Cell offset) {
                occupied.at(index(offset)) = value;
            });
        };

        const auto placed = std::ranges::any_of(
            std::views::zip(presents, quantities),
            [&](auto present_quantity) {
                auto& [present, quantity] = present_quantity;
                if (quantity == 0) { return false; }
                return std::ranges::any_of(
                    present.orientations,
                    [&](const Orientation& orientation) {
                        if (not fits_at(orientation)) { return false; }
                        mark(orientation, true);
                        --quantity;
                        const auto packed = pack(free_cell + 1);
                        ++quantity;
                        mark(orientation, false);
                        return packed;
                    }
                );
            }
        );
        if (placed) { return true; }
        auto packed = false;
        if (spare != 0) {
            --spare;
            packed = pack(free_cell + 1);
            ++spare;
        }
        if (not packed) { failed.insert(std::move(key)); }
        return packed;
    }
};
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto fits(
    const Farm&   farm,
    const Region& region
) -> bool {
    const auto presents = sum(region.quantities);
    // Presents fit in 3x3 boxes: no need to interlock them
    if ((region.width / 3) * (region.height / 3) >= presents) { return true; }
    const auto needed = sum(
        std::views::zip_transform(
            [](const Present& present, const Result quantity) { return present.area() * quantity; },
            farm.presents,
            region.quantities
        )
    );
    const auto area = region.width * region.height;
    if (needed > area) { return false; }
    auto packing = Packing{
        .presents   = farm.presents,
        // Presents rotate: the narrow side keeps the frontier short
        .width      = std::min(region.width, region.height),
        .height     = std::max(region.width, region.height),
        .occupied   = std::vector<bool>(static_cast<usize>(area), false),
        .quantities = region.quantities,
        .spare      = area - needed,
    };
    return packing.pack(0);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto farm = parse_input(input);
    return std::ranges::count_if(farm.regions, [&](const Region& region) {
        return fits(farm, region);
    });
}

// Day 12 has no second puzzle
[[nodiscard]] constexpr auto part2([[maybe_unused]] const std::string_view input) -> Result {
    return 0;
}

namespace tests {
inline constexpr auto input              = R"(0:
###
##.
##.

1:
###
##.
.##

2:
.##
###
##.

3:
##.
###
##.

4:
###
#..
###

5:
###
.#.
###

4x4: 0 0 0 0 2 0
12x5: 1 0 1 0 2 2
12x5: 1 0 1 0 3 2
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{0};

inline constexpr auto puzzle_expected_p1 = Result{599};
} // namespace tests

} // namespace aoc::y2025::day12
