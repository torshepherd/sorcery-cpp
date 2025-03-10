
// NTTPs (non-type template parameters)

template <int value_in>
struct constant {
  static constexpr int value = value_in;
};

// Any constant expression can be used as the NTTP
static_assert(constant<2 + 2>::value == 4);
