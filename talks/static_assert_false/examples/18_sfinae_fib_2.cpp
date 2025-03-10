
template <auto value, int (*)[2 - value] = nullptr>
//                    ^~~~~~~~~~~~~~~~~~
// "pointer to int array of size 2 - value"
constexpr auto fibonacci() {
  return value;
}

template <auto value, int (*)[value - 1] = nullptr>
constexpr auto fibonacci() {
  return fibonacci<value - 1>() + fibonacci<value - 2>();
}

static_assert(fibonacci<15>() == 610);
