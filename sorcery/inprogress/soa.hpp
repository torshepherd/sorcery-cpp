#pragma once

#include <cstddef>
#include <type_traits>

struct whatever {
  template <class T> operator T() {}
};

// Count the number of members in an aggregate by (ab-)using
// aggregate initialization
template <typename T> consteval size_t count_members(auto... members) {
  if constexpr (!requires { T{members...}; })
    return sizeof...(members) - 1;
  else
    return count_members<T>(members..., whatever{});
}

template <typename T> consteval size_t count_members_bindings() {
  if constexpr (requires(T t) {
                  [&] { [[maybe_unused]] auto &&[_1] = T{}; }();
                }) {
    return 1;
  }
  if constexpr (requires(T t) {
                  [&] { [[maybe_unused]] auto &&[_1, _2] = T{}; }();
                }) {
    return 2;
  }
}

template <typename T>
  requires std::is_aggregate_v<T>
class soa {
private:
};

struct Test {
  int a, b;
};

constexpr Test t{};

static_assert(count_members<Test>() == 2);
static_assert(count_members_bindings<Test>() == 2);