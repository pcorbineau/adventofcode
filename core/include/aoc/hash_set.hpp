#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <utility>
#include <vector>

namespace aoc {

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
        auto hash
            = std::ranges::fold_left(key, 0xcbf29ce484222325ULL, [](const u64 acc, const u64 word) {
                  return (acc ^ word) * 0x100000001b3ULL;
              });
        hash ^= hash >> 29U;
        return static_cast<usize>(hash % buckets_.size());
    }

    [[nodiscard]] constexpr auto bucket_of(const Key& key) -> std::vector<Key>& {
        return buckets_.at(index_of(key));
    }

    constexpr auto rehash(const usize count) -> void {
        auto old = std::exchange(buckets_, std::vector<std::vector<Key>>(count));
        for (auto& bucket : old) {
            for (auto& key : bucket) { bucket_of(key).push_back(std::move(key)); }
        }
    }
};

} // namespace aoc
