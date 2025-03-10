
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
// Attempts to substitute T = std::string into has_size_method(int)
// std::string{}.size() is valid, so Unused is deduced to be int
// Prefers the int overload instead of converting to float

static_assert(!has_size_method<int>(0));
// Attempts to substitute T = int into has_size_method(int)
// int{}.size() substitution fails, but is not an error
//              ^            ^          ^  ^   ^  ^ (SFINAE)
// Falls back to converting 0 to float
// Hovering over '0' shows 'converted to float'
