#include "../../../../sorcery/compile-time/deduction/t.hpp"
#include <cstddef>

template <auto... pack>
struct list {};

template <auto result>
struct MergeSortedLists {
  constexpr MergeSortedLists(auto...) {}
  static constexpr auto value = result;
};
template <auto result>
struct ExtractAndSort {
  constexpr ExtractAndSort(auto...) {}
  static constexpr auto value = result;
};
template <auto result>
struct MergeSort {
  constexpr MergeSort(auto...) {}
  static constexpr auto value = result;
};

// left/right pack only
template <auto... Ns, auto... Out>
MergeSortedLists(list<Ns...>, list<>, list<Out...>)
    -> MergeSortedLists<list<Out..., Ns...>{}>;
template <auto... Ms, auto... Out>
MergeSortedLists(list<>, list<Ms...>, list<Out...>) -> MergeSortedLists<
    MergeSortedLists(list<Ms...>{}, list<>{}, list<Out...>{}).value>;

// left head <= right head
template <auto N0, auto... Ns, auto M0, auto... Ms, auto... Out>
  requires(N0 <= M0)
MergeSortedLists(list<N0, Ns...>, list<M0, Ms...>, list<Out...>)
    -> MergeSortedLists<MergeSortedLists(list<Ns...>{}, list<M0, Ms...>{},
                                         list<Out..., N0>{})
                            .value>;

// left head > right head
template <auto N0, auto... Ns, auto M0, auto... Ms, auto... Out>
  requires(N0 > M0)
MergeSortedLists(list<N0, Ns...>, list<M0, Ms...>, list<Out...>)
    -> MergeSortedLists<MergeSortedLists(list<N0, Ns...>{}, list<Ms...>{},
                                         list<Out..., M0>{})
                            .value>;

// extract and "sort" a single t from a pack at i
template <auto... Ns, size_t i>
ExtractAndSort(index_sequence<i>, list<Ns>...)
    -> ExtractAndSort<list<Ns... [i]> {}>;

// extract and sort t from a pack at i, j, k, l...
template <auto... Ns, size_t i, size_t... jklmnop>
ExtractAndSort(index_sequence<i, jklmnop...>, list<Ns>...) -> ExtractAndSort<
    MergeSort(list<Ns... [i]> {}, list<Ns... [jklmnop]> {}...).value>;

// Sort empty/single value
template <auto N>
MergeSort(list<N>) -> MergeSort<t<N>{}>;

template <auto... Ns>
MergeSort(list<Ns>...) -> MergeSort<
    MergeSortedLists(
        ExtractAndSort(make_index_between<0, sizeof...(Ns) / 2>(),
                       list<Ns>{}...)
            .value,
        ExtractAndSort(make_index_between<sizeof...(Ns) / 2, sizeof...(Ns)>(),
                       list<Ns>{}...)
            .value,
        list<>{})
        .value>;

auto sorted = MergeSort(list<2>{}, list<9>{}, list<8>{}, list<5>{}, list<3>{},
                        list<33>{}, list<4>{}, list<0>{}, list<10>{})
                  .value;

template <int result>
struct CountRs {
  CountRs(auto) {}
  static constexpr int value = result;
};

CountRs(list<>) -> CountRs<0>;

template <char first, char... rest>
  requires(first == 'r')
CountRs(list<first, rest...>) -> CountRs<CountRs(list<rest...>{}).value + 1>;

template <char first, char... rest>
  requires(first != 'r')
CountRs(list<first, rest...>) -> CountRs<CountRs(list<rest...>{}).value>;

auto count_rs =
    CountRs(list<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>{}).value;