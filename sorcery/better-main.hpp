#pragma once

#include <cstddef>
#include <iterator>
#include <string_view>
#include <vector>

int better_main(const std::vector<std::string_view> &args);

auto main(const int argc, const char *const *const argv) -> int {
  std::vector<std::string_view> args(
      argv, std::next(argv, static_cast<std::ptrdiff_t>(argc)));
  better_main(args);
}
