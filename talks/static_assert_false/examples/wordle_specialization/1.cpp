
#include <algorithm>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>
constexpr auto word = "strawberry";

// template <int i = 0, int count = 0, char current_letter = word[i]>
// constexpr int count_rs = count_rs<i + 1, count>;

// template <int i, int count> constexpr int count_rs<i, count, '\0'> = count;

// template <int i, int count>
// constexpr int count_rs<i, count, 'r'> = count_rs<i + 1, count + 1>;

// constexpr int count_strawberry = count_rs<>;

// template <typename T, typename Unused = decltype(T{}.size())>
// constexpr bool has_size_method(int) {
//   return true;
// }

// template <typename> constexpr bool has_size_method(float) { return false; }

// static_assert(has_size_method<std::string>(0));
// static_assert(!has_size_method<int>(0));

template <auto v> struct constant {
  static constexpr auto value = v;
};

// template <char first> constexpr int count_rs() {
//   return (first == 'r' ? 1 : 0);
// }

// template <char first, char second, char... letters> constexpr int count_rs() {
//   return count_rs<first>() + count_rs<second, letters...>();
// }

// constexpr int number_of_rs =
//     count_rs<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>();

template <char... letters>
constexpr int count_rs = ((letters == 'r' ? 1 : 0) + ...);

constexpr int number_of_rs =
    count_rs<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>;

template <auto... pack1, auto... pack2>
constexpr void foo(constant<pack1...>, constant<pack2...>) {}

template <auto... pack> struct list {};

// Base case, no more letters to split
template <char... rs, char... others>
constexpr auto split_by_letter(list<>, list<rs...>, list<others...>) {
  return list<list<rs...>{}, list<others...>{}>{};
}

template <char first, char... remaining, char... rs, char... others>
constexpr auto split_by_letter(list<first, remaining...>, list<rs...>,
                               list<others...>)
  requires(first == 'r')
{
  return split_by_letter(list<remaining...>{}, list<rs..., first>{},
                         list<others...>{});
}
template <char first, char... remaining, char... rs, char... others>
constexpr auto split_by_letter(list<first, remaining...>, list<rs...>,
                               list<others...>)
  requires(first != 'r')
{
  return split_by_letter(list<remaining...>{}, list<rs...>{},
                         list<others..., first>{});
}

auto result =
    split_by_letter(list<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>{},
                    list<>{}, list<>{});

template <typename T> struct my_vector {
  // How do we get the overall type of the my_vector?
  template <typename Iter> my_vector(Iter begin, Iter end);
};

template <typename Iter>
my_vector(Iter begin, Iter end) -> my_vector<decltype(*(Iter{}))>;

void foo() {
  std::vector<int> v{1, 2, 3};
  my_vector v2{v.begin(), v.end()};
}