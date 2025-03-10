#include <vector>

template <typename T>
struct my_vector {
  template <typename Iter>
  my_vector(Iter begin, Iter end);
};

// ✨ Deduction guide ✨
template <typename Iter>
my_vector(Iter begin, Iter end) -> my_vector<decltype(0 + *Iter{})>;

void _() {

  std::vector<int> v{1, 2, 3};

  // "calls" the deduction guide to find T = int
  my_vector v2{v.begin(), v.end()};
}