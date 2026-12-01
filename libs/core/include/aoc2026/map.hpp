#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <ranges>
#include <type_traits>
#include <utility>
#include <vector>

namespace aoc2026 {

template <typename Key, typename Value> class Map {
public:
  using key_type = Key;
  using mapped_type = Value;
  using value_type = std::pair<Key, Value>;
  using container_type = std::vector<value_type>;
  using size_type = typename container_type::size_type;
  using difference_type = typename container_type::difference_type;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = typename container_type::iterator;
  using const_iterator = typename container_type::const_iterator;
  using reverse_iterator = typename container_type::reverse_iterator;
  using const_reverse_iterator =
      typename container_type::const_reverse_iterator;

  constexpr Map() = default;

  constexpr Map(std::initializer_list<value_type> init) {
    for (const auto &[key, value] : init)
      insert(key, value);
  }

  template <std::ranges::input_range R>
    requires std::convertible_to<std::ranges::range_reference_t<R>,
                                 value_type>
  constexpr Map(std::from_range_t, R &&range) {
    insert_range(std::forward<R>(range));
  }

  template <std::ranges::input_range R>
    requires std::convertible_to<std::ranges::range_reference_t<R>,
                                 value_type>
  constexpr void insert_range(R &&range) {
    for (auto &&elem : range) {
      value_type pair = std::forward<decltype(elem)>(elem);
      insert(pair.first, std::move(pair.second));
    }
  }

  [[nodiscard]] constexpr iterator find(const Key &key) {
    return std::ranges::find(data_, key, &value_type::first);
  }

  [[nodiscard]] constexpr const_iterator find(const Key &key) const {
    return std::ranges::find(data_, key, &value_type::first);
  }

  [[nodiscard]] constexpr bool contains(const Key &key) const {
    return find(key) != data_.end();
  }

  constexpr Value &operator[](const Key &key) {
    if (auto it = find(key); it != data_.end())
      return it->second;
    return data_.emplace_back(key, Value{}).second;
  }

  constexpr bool insert(const Key &key, Value value) {
    if (contains(key))
      return false;
    data_.emplace_back(key, std::move(value));
    return true;
  }

  constexpr bool erase(const Key &key) {
    auto it = find(key);
    if (it == data_.end())
      return false;
    data_.erase(it);
    return true;
  }

  constexpr iterator erase(const_iterator pos) { return data_.erase(pos); }
  constexpr iterator erase(const_iterator first, const_iterator last) {
    return data_.erase(first, last);
  }

  [[nodiscard]] constexpr std::size_t size() const { return data_.size(); }
  [[nodiscard]] constexpr bool empty() const { return data_.empty(); }
  constexpr void clear() { data_.clear(); }

  constexpr iterator begin() { return data_.begin(); }
  constexpr iterator end() { return data_.end(); }
  constexpr const_iterator begin() const { return data_.begin(); }
  constexpr const_iterator end() const { return data_.end(); }
  constexpr const_iterator cbegin() const { return data_.cbegin(); }
  constexpr const_iterator cend() const { return data_.cend(); }
  constexpr reverse_iterator rbegin() { return data_.rbegin(); }
  constexpr reverse_iterator rend() { return data_.rend(); }
  constexpr const_reverse_iterator rbegin() const { return data_.rbegin(); }
  constexpr const_reverse_iterator rend() const { return data_.rend(); }

  [[nodiscard]] constexpr value_type *data() { return data_.data(); }
  [[nodiscard]] constexpr const value_type *data() const {
    return data_.data();
  }

  constexpr bool operator==(const Map &) const = default;

private:
  container_type data_;
};

static_assert(std::ranges::contiguous_range<Map<int, int>>);
static_assert(std::ranges::sized_range<Map<int, int>>);
static_assert(std::ranges::common_range<Map<int, int>>);
static_assert(std::ranges::contiguous_range<const Map<int, int>>);
static_assert(std::is_same_v<std::ranges::range_value_t<Map<int, int>>,
                             std::pair<int, int>>);
static_assert([] {
  auto m = std::vector<std::pair<int, int>>{{1, 2}, {3, 4}, {1, 5}} |
           std::ranges::to<Map<int, int>>();
  return m.size() == 2 && m[1] == 2 && m[3] == 4;
}());

} // namespace aoc2026
