#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <vector>

namespace aoc {

// Closed interval [first, last]
struct Interval {
    Result first;
    Result last;

    constexpr auto operator<=>(const Interval&) const = default;

    [[nodiscard]] constexpr auto empty() const -> bool { return first > last; }
    [[nodiscard]] constexpr auto size() const -> Result { return last - first + 1; }
    [[nodiscard]] constexpr auto intersect(const Interval& other) const -> Interval {
        return {.first = std::max(first, other.first), .last = std::min(last, other.last)};
    }
};

// Sorted, disjoint and non adjacent intervals covering the same values
[[nodiscard]] constexpr auto merged(std::vector<Interval> intervals) -> std::vector<Interval> {
    std::ranges::sort(intervals);
    return std::ranges::fold_left(
        intervals,
        std::vector<Interval>{},
        [](auto merged, const Interval interval) {
            if (merged.empty() or merged.back().last + 1 < interval.first) {
                merged.push_back(interval);
            } else {
                merged.back().last = std::max(merged.back().last, interval.last);
            }
            return merged;
        }
    );
}

} // namespace aoc
