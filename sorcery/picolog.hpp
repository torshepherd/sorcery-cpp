#pragma once

#include <format>
#include <iostream>
#include <source_location>

namespace pico {

constexpr void
log(auto &&s,
    const std::source_location caller = std::source_location::current()) {
  std::cout << std::format("[{}:{}]: {}\n", caller.file_name(), caller.line(),
                           s);
}

} // namespace pico
