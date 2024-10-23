#pragma once

#include <optional>
namespace ternary {

struct {
  int x : 3, y : 5;
} bitfields;

constexpr int cursed(const bool condition) {
  int x = 0, y = 0;
  return (condition ?: y);
  (condition ? x : y) = 3;
  (condition ? bitfields.x : bitfields.y) = 1;
}

static_assert(cursed(true) == true);

#define orelse ?:

constexpr int cursed_optional(std::optional<int> opt = std::nullopt) {
  return *(opt orelse 3);
}

static_assert(cursed_optional(4) == 4);
static_assert(cursed_optional() == 3);

} // namespace ternary