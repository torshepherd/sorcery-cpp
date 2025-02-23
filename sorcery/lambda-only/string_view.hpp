#pragma once

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace lambda {

enum class member_function : uint8_t {
  ctor,
  _assign,
  begin,
  end,
  at,
  size,
  empty,
  remove_prefix,
  substr,
  starts_with,
};

template <typename... Expected>
constexpr auto To = []<typename... Actual>(Actual &&...) {
  if constexpr (sizeof...(Expected) == sizeof...(Actual))
    return (std::convertible_to<Actual, Expected> && ...);
  return false;
};
constexpr auto begin(const auto &v) {
  return v.template operator()<member_function::begin>();
}
constexpr auto end(const auto &v) {
  return v.template operator()<member_function::end>();
}

constexpr auto string_view =
    [data_ = (const char *){},
     len_ = 0UZ]<auto call = member_function::ctor, typename... Ts>(
        this auto &&self, const Ts &...args) noexcept {
      using enum member_function;

      if constexpr (call == ctor && To<>(Ts{}...))
        return std::as_const(self);
      else if constexpr (call == ctor && (To<const char *>(Ts{}...) ||
                                          To<const char *, size_t>(Ts{}...))) {
        auto out = self()()() /* I can do this all day */ ()()()()();
        out.template operator()<_assign>(args...);
        return out;

      } else if constexpr (call == _assign && To<const char *>(Ts{}...))
        data_ = args...[0], len_ = __builtin_strlen(data_);
      else if constexpr (call == _assign && To<const char *, size_t>(Ts{}...))
        data_ = args...[0], len_ = static_cast<size_t>(args...[1]);

      else if constexpr (call == begin && To<>(Ts{}...))
        return data_;
      else if constexpr (call == end && sizeof...(args) == 0)
        return data_ + len_;
      else if constexpr (call == at && To<size_t>(Ts{}...))
        return *(data_ + args...[0]);
      else if constexpr (call == size && To<>(Ts{}...))
        return len_;
      else if constexpr (call == empty && To<>(Ts{}...))
        return len_ == 0UZ;

      else if constexpr (call == remove_prefix && To<size_t>(Ts{}...))
        data_ += args...[0], len_ -= static_cast<size_t>(args...[0]);

      else if constexpr (call == substr && To<size_t, size_t>(Ts{}...))
        return (self)(data_ + args...[0], args...[1]);

      else if constexpr (call == substr && To<size_t>(Ts{}...))
        return (self)(data_ + args...[0]);

      else if constexpr (call == starts_with && To<const char *>(Ts{}...))
        return self.template operator()<substr>(
                   0, __builtin_strlen(args...[0])) == (self)(args...[0]);

      else
        []<int = 0> { static_assert(false, "No matching function"); }();
    };

constexpr bool operator==(const auto &v, const auto &other) {
  if constexpr (std::convertible_to<decltype(other), const char *>)
    return v == string_view(other);
  else if constexpr (std::convertible_to<decltype(v), const char *>)
    return string_view(v) == other;
  else
    return v.template operator()<member_function::size>() ==
               other.template operator()<member_function::size>() &&
           std::equal(begin(v), end(v), begin(other));
}

// Unit tests
static_assert([] {
  using enum member_function;

#define EXPECT(cond)                                                           \
  if (!(cond))                                                                 \
    return false;

  EXPECT(string_view().template operator()<empty>())
  EXPECT(string_view() == "")

  const char *expected = "hello there";
  auto test = string_view(expected);
  EXPECT(test == expected)

  for (const auto c : test) {
    // Can use it in loops!
    (void)c;
  }

  EXPECT(test.template operator()<at>(0) == expected[0])
  EXPECT(test.template operator()<size>() == 11)
  test.template operator()<remove_prefix>(3);
  EXPECT("lo there" == test)
  EXPECT(test.template operator()<substr>(3, 3) == "the")
  EXPECT(test.template operator()<starts_with>("lo t"))

  return true;
}());

} // namespace lambda

