
template <auto value, int (*)[2 - value] = nullptr>
//                    ^~~~~~~~~~~~~~~~~~
// "pointer to int array of size 2 - value"
constexpr auto fibonacci() {
  return value;
}

static_assert(fibonacci<1>() == 1);

constexpr auto doesnt_compile = fibonacci<2>();
