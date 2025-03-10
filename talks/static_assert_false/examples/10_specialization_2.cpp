
template <int value_in>
struct is_zero {
  static constexpr bool value = false;
};

// "Explicit specialization"
template <>
struct is_zero<0> {
  static constexpr bool value = true;
};

static_assert(is_zero<0>::value);
static_assert(!is_zero<1>::value);
