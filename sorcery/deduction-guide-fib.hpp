#pragma once

#include <cstddef>

template <size_t>
struct Magic {};

template <size_t n_>
struct fib {
  constexpr fib(auto) {}
  size_t n = n_;
};

template <size_t m>
fib(Magic<m>) -> fib<[] -> size_t {
  if constexpr (m == 0) {
    return 0;
  } else if constexpr (m == 1) {
    return 1;
  } else {
    return fib(Magic<m - 1>()).n + fib(Magic<m - 2>()).n;
  }
}()>;

static_assert(fib(Magic<14>()).n == 377);