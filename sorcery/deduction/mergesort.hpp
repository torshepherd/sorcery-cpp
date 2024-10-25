#pragma once

#include <cstddef>

#include "t.hpp"

namespace sorcery {

// Stubs
template <auto result> struct MergeSortedTs {
  constexpr MergeSortedTs(auto...) {}
  constexpr auto operator*() -> decltype(result) { return {}; }
};
template <auto result> struct ExtractAndSort {
  constexpr ExtractAndSort(auto...) {}
  constexpr auto operator*() -> decltype(result) { return {}; }
};
template <auto result> struct MergeSort {
  constexpr MergeSort(auto...) {}
  constexpr auto operator*() -> decltype(result) { return {}; }
};

// left/right pack only
template <auto... Ns, auto... Out>
MergeSortedTs(t<Ns...>, t<>, t<Out...>) -> MergeSortedTs<v<Out..., Ns...>>;
template <auto... Ms, auto... Out>
MergeSortedTs(t<>, t<Ms...>, t<Out...>) -> MergeSortedTs<v<Out..., Ms...>>;

// left head <= right head
template <auto N0, auto... Ns, auto M0, auto... Ms, auto... Out>
  requires(N0 <= M0)
MergeSortedTs(t<N0, Ns...>, t<M0, Ms...>, t<Out...>)
    -> MergeSortedTs<*MergeSortedTs(v<Ns...>, v<M0, Ms...>, v<Out..., N0>)>;

// left head > right head
template <auto N0, auto... Ns, auto M0, auto... Ms, auto... Out>
  requires(N0 > M0)
MergeSortedTs(t<N0, Ns...>, t<M0, Ms...>, t<Out...>)
    -> MergeSortedTs<*MergeSortedTs(v<N0, Ns...>, v<Ms...>, v<Out..., M0>)>;

// extract and "sort" a single t from a pack at i
template <auto... Ns, size_t i>
ExtractAndSort(index_sequence<i>,
               t<Ns>...) -> ExtractAndSort<__type_pack_element<i, t<Ns>...>{}>;

// extract and sort t from a pack at i, j, k, l...
template <auto... Ns, size_t i, size_t... jklmnop>
ExtractAndSort(index_sequence<i, jklmnop...>, t<Ns>...)
    -> ExtractAndSort<*MergeSort(__type_pack_element<i, t<Ns>...>{},
                                 __type_pack_element<jklmnop, t<Ns>...>{}...)>;

// Sort empty/single value
MergeSort(t<>) -> MergeSort<v<>>;
template <auto N> MergeSort(t<N>) -> MergeSort<v<N>>;

template <auto... Ns>
MergeSort(t<Ns>...)
    -> MergeSort<*MergeSortedTs(
        *ExtractAndSort(make_index_between<0, sizeof...(Ns) / 2>(), v<Ns>...),
        *ExtractAndSort(make_index_between<sizeof...(Ns) / 2, sizeof...(Ns)>(),
                        v<Ns>...),
        v<>)>;

auto sorted = *MergeSort(2_v, 9_v, 8_v, 5_v, 3.3_v, 33_v, 4_v, 0_v, 10_v);

} // namespace sorcery