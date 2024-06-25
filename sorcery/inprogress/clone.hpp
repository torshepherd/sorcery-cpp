#pragma once

#include <concepts>

template <typename T> struct enable_clone {
  // Copying is a compiler warning. Compile with -Wdeprecated-declarations to
  // enable
  [[deprecated("Copy occurred here. If you meant to copy, use "
               "::clone()")]] constexpr enable_clone(const enable_clone
                                                         &) noexcept = default;
  [[deprecated("Copy occurred here. If you meant to copy, use "
               "::clone()")]] constexpr enable_clone &
  operator=(const enable_clone &) noexcept = default;

  // Other SMFs are normal
  constexpr enable_clone() = default;
  constexpr ~enable_clone() = default;
  constexpr enable_clone(enable_clone &&) noexcept = default;
  constexpr enable_clone &operator=(enable_clone &&) noexcept = default;

  // Clone is a no-op
};

template <std::copyable T> [[nodiscard]] constexpr auto clone(const T &in) {
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
  return in;
#pragma GCC diagnostic pop
}
