#include <vector>

template <typename T>
struct my_vector {
  template <typename Iter>
  my_vector(Iter begin, Iter end);
};

// ✨ Deduction guide ✨
template <typename Iter>
//        ^~~~~~~~~~~~~
// Template params must be deducible
// Doesn't need to be a template 🤯
my_vector(Iter begin, Iter end) -> my_vector<decltype(0 + *Iter{})>;
// ^~~~~~~~~~~~~~~~~~~~~~~~~~~~    ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//   Must match a constructor       The specialization it deduces to

void _() {

  std::vector<int> v{1, 2, 3};

  // "calls" the deduction guide to find T = int
  my_vector v2{v.begin(), v.end()};
}