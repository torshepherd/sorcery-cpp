#include "sorcery/forget.hpp"

// Try compiling with -fsanitize=leak!
// ... and yet -fsanitize=undefined doesn't complain...?

#include <array>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <vector>

auto main() -> int {

  mem::forget(std::make_unique<int>(42));

  auto p = std::make_unique<int>(42);
  mem::forget(std::move(p));

  mem::forget(std::vector<double>{1., 2., 3.});

  [[maybe_unused]] auto *sanity_check = malloc(11);

  std::cout << "We should have leaked " << 11 << " + "
            << sizeof(std::array{1., 2., 3.}) << " + " << sizeof(int) << " + "
            << sizeof(int) << " byte(s) at exit. How did we do?\n";

  return 0;
}
