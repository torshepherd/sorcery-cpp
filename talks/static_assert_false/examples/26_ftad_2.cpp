
template <auto... pack>
struct list {};

template <auto... pack>
constexpr auto sum(list<pack...>) {
  return (pack + ...);
}

static_assert(sum(list<1, 2, 3>{}) == 6);
