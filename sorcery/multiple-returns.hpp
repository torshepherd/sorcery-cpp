// IWYU pragma: always_keep
#pragma once

#include <tuple>
#include <type_traits>
#include <utility>

namespace multiple_returns {
namespace detail {
template <typename> struct is_tuple : std::false_type {};

template <typename... T> struct is_tuple<std::tuple<T...>> : std::true_type {};

template <typename T> constexpr auto is_tuple_v = is_tuple<T>::value;
} // namespace detail
template <typename Rest, typename Tup>
constexpr decltype(auto) operator,(Rest &&a, Tup &&b) {
  if constexpr (detail::is_tuple_v<Rest>)
    return std::tuple_cat(std::forward<Rest>(a), std::forward_as_tuple<Tup>(b));
  else
    return std::tuple{std::forward<Rest>(a), std::forward<Tup>(b)};
}

} // namespace multiple_returns
