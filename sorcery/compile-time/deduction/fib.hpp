#pragma once

#include "t.hpp"

#include <cstdlib>

template <auto n> struct fib {
  template <auto v> constexpr fib(t<v>) {}
  constexpr operator decltype(n)() { return n; }
};

template <auto m>
fib(t<m>) -> fib<[] {
  if constexpr (m == 0) {
    return decltype(m)(0);
  } else if constexpr (m == 1) {
    return decltype(m)(1);
  } else {
    return fib(v<m - 1>) + fib(v<m - 2>);
  }
}()>;

constexpr auto p = 14_v;

static_assert(fib(14_v) == 377);