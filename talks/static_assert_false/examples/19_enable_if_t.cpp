#include <type_traits>

template <auto value, std::enable_if_t<(value <= 1), int> = 0>
constexpr auto fibonacci() {
  return value;
}

template <auto value, std::enable_if_t<(value > 1), int> = 0>
constexpr auto fibonacci() {
  return fibonacci<value - 1>() + fibonacci<value - 2>();
}

static_assert(fibonacci<15>() == 610);