#include <vector>

template <typename T>
struct my_vector {
  template <typename Iter>
  my_vector(Iter begin, Iter end);
};

void _() {

  std::vector<int> v{1, 2, 3};

  // We can easily deduce Iter...
  // but compiler doesn't know how to deduce T
  my_vector v2{v.begin(), v.end()};
}