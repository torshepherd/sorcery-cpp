
template <auto value>
  requires(value <= 1)
constexpr auto fibonacci() {
  return value;
}

template <auto value>
  requires(value > 1)
constexpr auto fibonacci() {
  return fibonacci<value - 1>() + fibonacci<value - 2>();
}

static_assert(fibonacci<15>() == 610);
