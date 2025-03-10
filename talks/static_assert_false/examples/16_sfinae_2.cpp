
#include <string>

template <typename T, typename Unused = decltype(T{}.size())>
constexpr bool has_size_method(int) {
  return true;
}

template <typename>
constexpr bool has_size_method(float) {
  return false;
}

static_assert(has_size_method<std::string>(0));

static_assert(!has_size_method<int>(0));
