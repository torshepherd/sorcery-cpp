template <auto... pack>
struct list {};

template <int result>
struct CountRs {
  // "universal constructor", takes one of anything
  constexpr CountRs(auto) {}
  static constexpr int value = result;
};

// No r's in an empty list
CountRs(list<>) -> CountRs<0>;

template <char first, char... rest>
  requires(first == 'r') //                     v~ missing template param
CountRs(list<first, rest...>) -> CountRs<CountRs(list<rest...>{}).value + 1>;
//      ^~~~~~~~~~~~~~~~~~~~             ^~~~~~~~~~~~~~~~~~~~~~~~
//       at least one letter                Recursive deduction

template <char first, char... rest>
  requires(first != 'r') //                     v~ missing template param
CountRs(list<first, rest...>) -> CountRs<CountRs(list<rest...>{}).value>;
//      ^~~~~~~~~~~~~~~~~~~~             ^~~~~~~~~~~~~~~~~~~~~~~~
//       at least one letter                Recursive deduction

auto count_rs =
    CountRs(list<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>{}).value;