#include "sorcery/coro/co-cache.hpp"
#include "sorcery/coro/cppweekly-cache.hpp"
#include "sorcery/multiple-returns.hpp"

#include <cassert>
#include <cstddef>
#include <tuple>
#include <vector>

// By bringing in this namespace, you can return multiple values now!
using namespace multiple_returns;
// (... assuming you don't put two non-class or enum types in a row before a
// class or enum type. Yes I know it's strange)

constexpr auto rotl3(auto &&a, auto &&b, auto &&c) {
  // Good lord...
  return b, c, a;
};

// All this work just to avoid writing "std::tuple" lol
constexpr auto rotl(auto &&first, auto &&...rest) {
  // Good lord...
  return (rest, ...), first;
};

// This was Jason's idea for a cached fibonacci function
std::size_t cached_fib(std::size_t i) {
  if (i < 2) {
    return i;
  }

  return cppweekly::cache(cached_fib, i - 1) +
         cppweekly::cache(cached_fib, i - 2);
}

// ... and this is how you can do it with coroutines?
static_cache<std::size_t> fib(std::size_t i) {
  if (i < 2) {
    co_return i;
  }

  co_return fib(i - 1) + fib(i - 2);
}

auto main() -> int {
  auto &&[a, b, c] = rotl(1, 2, std::vector{4, 83});
  assert(a == 2);
  assert((b == std::vector{4, 83}));
  assert(c == 1);
  static_assert(std::tuple{2, std::vector{4, 83}, 1} ==
                rotl(1, 2, std::vector{4, 83}));

  // Fib
  assert(fib(90) == 2880067194370816120);

  return 0;
}
