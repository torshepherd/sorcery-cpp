#include <vector>

template <typename T>
int f(const std::vector<T> &v) {
  return 0;
}

auto _ = f(std::vector<int>{1, 2, 3});

// the same as f<int>(std::vector<int>{1, 2, 3});