#pragma once

#include <map>
#include <tuple>
#include <type_traits>

namespace deco {
#if 0
// Ideal code:
template <typename T, auto&& F>
co_decorator<T> static_cache(auto&&... args) {
    static std::map<std::tuple<std::decay_t<decltype(args)>...>, T> cache{};
    auto key = std::tuple{std::forward<decltype(args)>(args)...};
    if (auto it = cache.find(key); it != cache.end()) {
        co_return it->second;
    }
    auto result = F(std::forward<decltype(args)>(args)...);
    cache.insert({key, result});
    co_return result;
}
#endif

template <typename ReturnType> struct co_decorator {
  co_decorator(auto &&F) : i(i) {}
};

// Good enough code:
template <typename T, auto &&F>
constexpr inline co_decorator<T> static_cache = [](auto &&...args) {
  static std::map<std::tuple<std::decay_t<
  decltype(args)
  >...
  >, T> cache{};
  auto key = std::tuple{std::forward<decltype(args)>(args)...};
  if (auto it = cache.find(key); it != cache.end()) {
    co_return it->second;
  }
  auto result = F(
    std::forward<decltype(args)>(args)...
    );
  cache.insert({key, result});
  co_return result;
};

static_cache<std::size_t> deco_fib(std::size_t i) {
  if (i < 2) {
    co_return i;
  }

  co_return deco_fib(i - 1) + deco_fib(i - 2);
}
} // namespace deco
