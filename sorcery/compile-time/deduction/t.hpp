#pragma once

#include <cstddef>
#include <cstdint>
namespace {
// https://github.com/TartanLlama/tl/blob/master/include/tl/integer_sequence.hpp
// CC0 license
template <class T, T... Ns>
struct integer_sequence {
  using type = integer_sequence;
  using value_type = T;
  static constexpr size_t size() { return sizeof...(Ns); }
};

namespace detail {
template <class T, class Seq1, class Seq2>
struct merge;

template <class T, size_t... Idx1, size_t... Idx2>
struct merge<T, integer_sequence<T, Idx1...>, integer_sequence<T, Idx2...>>
    : integer_sequence<T, Idx1..., (sizeof...(Idx1) + Idx2)...> {};

// Adds Offset to every index in an integer sequence
template <class T, size_t Offset, size_t... Idx>
integer_sequence<T, (Idx + Offset)...>
    offset_integer_sequence(integer_sequence<T, Idx...>);

template <class T, size_t N>
struct make_integer_sequence
    : detail::merge<T, typename make_integer_sequence<T, N / 2>::type,
                    typename make_integer_sequence<T, N - N / 2>::type> {};

template <class T>
struct make_integer_sequence<T, 0> : integer_sequence<T> {};
template <class T>
struct make_integer_sequence<T, 1> : integer_sequence<T, 0> {};
} // namespace detail

template <class T, size_t N>
using make_integer_sequence =
    typename detail::make_integer_sequence<T, N>::type;

template <size_t... Idx>
using index_sequence = integer_sequence<size_t, Idx...>;

template <size_t N>
using make_index_sequence = make_integer_sequence<size_t, N>;

template <class... Ts>
using index_sequence_for = make_index_sequence<sizeof...(Ts)>;

template <size_t From, size_t N>
using make_index_between =
    decltype(detail::offset_integer_sequence<size_t, From>(
        make_index_sequence<N - From>{}));
} // namespace

template <auto front, auto... Idxs>
constexpr auto pack_front = front;

template <char c>
concept is_digit = (c >= '0' && c <= '9');
template <char c>
constexpr auto as_digit = c - '0';

template <auto p>
  requires(p < 39)
constexpr uint64_t ten_to_the = [] {
  if constexpr (p > 0)
    return ten_to_the<p - 1> * 10;
  return uint64_t(1);
}();

template <auto... ours>
struct t {
  template <auto... others>
  constexpr bool operator==(t<others...>) {
    return sizeof...(ours) == sizeof...(others) && ((ours == others) && ...);
  }
};
template <auto... Ns>
constexpr auto v = t<Ns...>{};

namespace literals {
template <char... cs>
  requires(((is_digit<cs> || cs == '.') && ...) &&
           ((cs == '.' ? 1 : 0) + ...) <= 1)
constexpr auto operator""_v() -> t<[]<size_t... Idxs>(index_sequence<Idxs...>) {
  if constexpr (((cs == '.') || ...)) {
    constexpr auto decimal_idx =
        ((cs == '.' ? (sizeof...(cs) - Idxs - 1) : 0) + ...);
    return ((static_cast<double>(cs == '.' ? 0 : as_digit<cs>) *
             static_cast<double>(
                 ten_to_the<sizeof...(cs) - Idxs -
                            (sizeof...(cs) - Idxs - 1 > decimal_idx ? 2
                                                                    : 1)>)) +
            ...) /
           ten_to_the<decimal_idx>;
  } else
    return ((static_cast<uint64_t>(as_digit<cs>) *
             ten_to_the<sizeof...(cs) - Idxs - 1>)+...);
}(make_index_sequence<sizeof...(cs)>{})> {
  return {};
}
static_assert(3.34_v == v<3.34>);
static_assert(00309.0000020000000000_v == v<309.000002>);
static_assert(0_v == v<0.>);
static_assert(.0_v == v<0x0>);
} // namespace literals
using namespace literals; // Get the nice 2_v syntax