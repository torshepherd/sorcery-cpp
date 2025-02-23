// IWYU pragma: always_keep
#pragma once

#include <tuple>
#include <type_traits>
#include <utility>

namespace multiple_returns {

namespace detail {
template <typename> struct is_tuple : std::false_type {};
template <typename... T> struct is_tuple<std::tuple<T...>> : std::true_type {};
} // namespace detail
template <typename T>
concept IsTuple = detail::is_tuple<T>::value;

template <IsTuple Rest, typename Tup>
constexpr decltype(auto) operator,(Rest &&a, Tup &&b) {
  return std::tuple_cat(std::forward<Rest>(a), std::forward_as_tuple<Tup>(b));
}

template <typename Rest, typename Tup>
constexpr decltype(auto) operator,(Rest &&a, Tup &&b) {
  return std::tuple{std::forward<Rest>(a), std::forward<Tup>(b)};
}

} // namespace multiple_returns
