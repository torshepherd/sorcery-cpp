#pragma once

#include <type_traits>
#include <utility>

#define MEM_FWD(...) std::forward<decltype(__VA_ARGS__)>(__VA_ARGS__)

namespace mem {

namespace detail {

template <typename T>
union BlackHole {
  T what_can_never_be;

  [[gnu::always_inline]] constexpr BlackHole(auto &&what_once_was)
      : what_can_never_be(MEM_FWD(what_once_was)) {}

  [[gnu::always_inline]] ~BlackHole() {}
};

BlackHole(auto &&what_once_was)
    -> BlackHole<std::decay_t<decltype(what_once_was)>>;

} // namespace detail

[[gnu::always_inline]] constexpr void forget(auto &&bye_bye_now) {
  detail::BlackHole(MEM_FWD(bye_bye_now));
}

} // namespace mem