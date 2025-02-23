#pragma once

#include <array>
template <int i>
constexpr int foo(std::array<int, i>) {
  return i;
}

static_assert(foo(std::array<int, 3>{1, 2, 3}) == 1);