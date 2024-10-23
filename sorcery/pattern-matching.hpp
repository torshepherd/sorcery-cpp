#pragma once

#include <iostream>
#include <variant>
#include <vector>

#define match_variant(V)                                                       \
  try {                                                                        \
    std::visit([](auto &&v) { throw std::forward<decltype(v)>(v); }, (V));     \
  }

#define match_case(...) catch (__VA_ARGS__)
#define match_default() catch (...)

void foo() {
  std::variant<std::vector<int>, char, double> my_variant =
      std::vector{1, 2, 3};

  match_variant(my_variant) //
      match_case(const std::vector<int> &v) {
    std::cout << "Got vector!";
  }
  match_default() { std::cout << "Not a vector!"; }
}