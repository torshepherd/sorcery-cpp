#pragma once

#include <cassert>
#include <cstdint>
#include <cstring>
#include <limits>
#include <optional>
#include <source_location>
#include <type_traits>
#include <utility>

namespace dont_touch {

consteval char *constexpr_strstr(const char *s1, const char *s2) {
  size_t n = __builtin_strlen(s2);
  while (*s1)
    if (!__builtin_memcmp(s1++, s2, n))
      return (char *)(s1 - 1);
  return nullptr;
}

template <auto val> consteval const char *fn_name() {
  return std::source_location::current().function_name();
}

enum class a { b };
static constexpr int offset = [] {
  const auto *test_name = fn_name<a::b>();
  auto *found = constexpr_strstr(test_name, "dont_touch::a::b");
  assert(found);
  return found - test_name;
}();

} // namespace dont_touch

template <typename T>
  requires std::is_enum_v<T>
class compressed_optional {
private:
  using U = std::underlying_type_t<T>;
  static constexpr auto not_value = [] {
    return []<U u>(this auto self) {
      if constexpr (u != std::numeric_limits<U>::max()) {
        if constexpr (dont_touch::fn_name<static_cast<T>(
                          u)>()[dont_touch::offset] != '(') {
          return self.template operator()<u + 1>();
        }
        return u;
      }
      throw "";
    }.template operator()<std::numeric_limits<U>::min()>();
  }();

  // Begin data members:
  U value_;
  // That's it!

public:
  constexpr compressed_optional() noexcept : value_(not_value) {}
  constexpr compressed_optional(std::nullopt_t) noexcept : value_(not_value) {}
  constexpr compressed_optional(T t) noexcept : value_(std::to_underlying(t)) {}
};

enum class Test : char { a, b, c };
static_assert(sizeof(compressed_optional<Test>) == sizeof(Test));