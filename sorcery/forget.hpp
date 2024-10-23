#pragma once

#include <type_traits>
#include <utility>

namespace mem {

namespace detail {
template <typename T> union BlackHole {
  T what_can_never_be;

  template <typename U>
  [[gnu::always_inline]] constexpr BlackHole(U &&what_once_was)
      : what_can_never_be(std::forward<U>(what_once_was)) {}

  [[gnu::always_inline]] ~BlackHole() {}
};
template <typename U>
BlackHole(U &&what_once_was) -> BlackHole<std::decay_t<U>>;
} // namespace detail

template <typename T>
[[gnu::always_inline]] constexpr void forget(T &&bye_bye_now) {
  detail::BlackHole(std::forward<T>(bye_bye_now));
}

} // namespace mem