#pragma once

#include <aoc/types.hpp>

#include <optional>
#include <utility>
#include <vector>

namespace aoc {

// Constexpr hash map from `u64` keys, open addressing with linear probing
template <typename Value>
class U64Map {
  public:
    [[nodiscard]] constexpr auto find(const u64 key) const -> std::optional<Value> {
        const auto& slot = slots_.at(index_of(key));
        if (not slot.has_value()) { return std::nullopt; }
        return slot->second;
    }

    constexpr auto
    set(const u64 key,
        Value     value) -> void {
        auto& slot = slots_.at(index_of(key));
        if (not slot.has_value()) {
            ++size_;
            slot.emplace(key, std::move(value));
            if (2 * size_ > slots_.size()) { rehash(); }
            return;
        }
        slot->second = std::move(value);
    }

  private:
    using Slot = std::optional<std::pair<u64, Value>>;

    // Power of two: indices are masked with size - 1
    std::vector<Slot> slots_ = std::vector<Slot>(64);
    usize             size_  = 0;

    // Slot holding `key`, or the empty slot where it would go
    [[nodiscard]] constexpr auto index_of(const u64 key) const -> usize {
        // 2^64 / golden ratio (Fibonacci hashing), then fold the well-mixed high half down
        constexpr auto multiplier  = u64{0x9e3779b97f4a7c15};
        auto           hash        = key * multiplier;
        hash                      ^= hash >> (8U * sizeof(u32));
        auto index                 = static_cast<usize>(hash) & (slots_.size() - 1);
        while (true) {
            const auto& slot = slots_.at(index);
            if (not slot.has_value() or slot->first == key) { return index; }
            index = (index + 1) & (slots_.size() - 1);
        }
    }

    constexpr auto rehash() -> void {
        auto old = std::exchange(slots_, std::vector<Slot>(slots_.size() * 2));
        for (auto& slot : old) {
            if (slot.has_value()) { slots_.at(index_of(slot->first)) = std::move(slot); }
        }
    }
};

} // namespace aoc
