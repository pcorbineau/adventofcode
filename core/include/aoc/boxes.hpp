#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <array>
#include <utility>
#include <vector>

namespace aoc {

// Axis-aligned box of integer cells, bounds inclusive
template <usize N>
struct Box {
    std::array<i64, N> low;
    std::array<i64, N> high;

    [[nodiscard]] constexpr auto volume() const noexcept -> i64 {
        i64 result = 1;
        for (usize axis = 0; axis < N; ++axis) { result *= high.at(axis) - low.at(axis) + 1; }
        return result;
    }

    // Empty when some low > high
    [[nodiscard]] constexpr auto intersect(const Box& other) const noexcept -> Box {
        auto result = Box{};
        for (usize axis = 0; axis < N; ++axis) {
            result.low.at(axis)  = std::max(low.at(axis), other.low.at(axis));
            result.high.at(axis) = std::min(high.at(axis), other.high.at(axis));
        }
        return result;
    }

    [[nodiscard]] constexpr auto empty() const noexcept -> bool {
        for (usize axis = 0; axis < N; ++axis) {
            if (low.at(axis) > high.at(axis)) { return true; }
        }
        return false;
    }
};

// Union of boxes kept as disjoint boxes
template <usize N>
class DisjointBoxes {
  public:
    // Turns the cells of `box` on or off
    constexpr auto assign(
        const Box<N>& box,
        const bool    on
    ) -> void {
        auto kept = std::vector<Box<N>>{};
        kept.reserve(boxes_.size());
        for (const auto& current : boxes_) {
            if (current.intersect(box).empty()) {
                kept.push_back(current);
                continue;
            }
            // Slice off the parts of `current` outside `box`, one axis at a time
            auto rest = current;
            for (usize axis = 0; axis < N; ++axis) {
                if (rest.low.at(axis) < box.low.at(axis)) {
                    auto piece          = rest;
                    piece.high.at(axis) = box.low.at(axis) - 1;
                    rest.low.at(axis)   = box.low.at(axis);
                    kept.push_back(piece);
                }
                if (rest.high.at(axis) > box.high.at(axis)) {
                    auto piece         = rest;
                    piece.low.at(axis) = box.high.at(axis) + 1;
                    rest.high.at(axis) = box.high.at(axis);
                    kept.push_back(piece);
                }
            }
        }
        if (on) { kept.push_back(box); }
        boxes_ = std::move(kept);
    }

    [[nodiscard]] constexpr auto volume() const noexcept -> i64 {
        i64 result = 0;
        for (const auto& box : boxes_) { result += box.volume(); }
        return result;
    }

  private:
    std::vector<Box<N>> boxes_;
};

} // namespace aoc
