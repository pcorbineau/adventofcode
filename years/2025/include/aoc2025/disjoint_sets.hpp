#pragma once

#include <aoc2025/types.hpp>

#include <numeric>
#include <utility>
#include <vector>

namespace aoc2025 {

// Union-find over the nodes 0..size-1
class DisjointSets {
  public:
    constexpr explicit DisjointSets(const usize size)
        : parents_(size),
          sizes_(
              size,
              1
          ),
          count_{size} {
        std::ranges::iota(parents_, usize{0});
    }

    [[nodiscard]] constexpr auto find(usize node) -> usize {
        while (parents_.at(node) != node) {
            parents_.at(node) = parents_.at(parents_.at(node));
            node              = parents_.at(node);
        }
        return node;
    }

    // False when already in the same set
    constexpr auto unite(
        const usize lhs,
        const usize rhs
    ) -> bool {
        auto root  = find(lhs);
        auto other = find(rhs);
        if (root == other) { return false; }
        if (sizes_.at(root) < sizes_.at(other)) { std::swap(root, other); }
        parents_.at(other)  = root;
        sizes_.at(root)    += sizes_.at(other);
        --count_;
        return true;
    }

    // Number of nodes in the set of `node`
    [[nodiscard]] constexpr auto size_of(const usize node) -> usize {
        return sizes_.at(find(node));
    }

    // Number of sets
    [[nodiscard]] constexpr auto count() const noexcept -> usize { return count_; }

  private:
    std::vector<usize> parents_;
    std::vector<usize> sizes_;
    usize              count_;
};

} // namespace aoc2025
