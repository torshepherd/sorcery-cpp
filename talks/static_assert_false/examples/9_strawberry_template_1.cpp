
// More convenient version of std::integral_constant
template <auto v>
struct constant {
  static constexpr auto value = v;
};
