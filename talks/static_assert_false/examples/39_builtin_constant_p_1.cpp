
constexpr int nonnegative[__INT_MAX__] = {};

constexpr bool less_than_or_eq(int a, int b) {
  return __builtin_constant_p(nonnegative[b - a]);
}

static_assert(less_than_or_eq(3, 5));
static_assert(!less_than_or_eq(4, 2));
