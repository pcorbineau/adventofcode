#pragma once

#include <aoc/iterate.hpp>

#include <algorithm>
#include <vector>

namespace aoc {

// Every permutation of `values`, in lexicographic order from the sorted one
template <typename T>
[[nodiscard]] constexpr auto permutations(std::vector<T> values) -> std::vector<std::vector<T>> {
    std::ranges::sort(values);
    auto result = std::vector<std::vector<T>>{};
    repeat_until([&] {
        result.push_back(values);
        return not std::ranges::next_permutation(values).found;
    });
    return result;
}

} // namespace aoc
