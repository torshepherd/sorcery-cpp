#include <algorithm>
#include <climits>
#include <type_traits>

// Theorem I: UB is not allowed in constexpr
// Proof:

constexpr int a = INT_MAX + 1;

// Theorem II: Reading off the end of an array is UB
// Proof:

constexpr int two_numbers[2] = {1, 2};

constexpr int b = two_numbers[2];

// Theorem III: We can detect whether things are a constant
//              expression with __builtin_constant_p()
// Proof:

constexpr int dummy[INT_MAX] = {};

static_assert(__builtin_constant_p(dummy[0]));
static_assert(!__builtin_constant_p(dummy[-1]));

// Corollary: We can check if an array is sorted knowing only
//            the ptr to the start and no < or > comparisons

consteval auto is_sorted(auto *begin) -> bool {
  for (auto *left = begin++; __builtin_constant_p(*begin); ++begin, ++left)
    if (__builtin_constant_p(dummy[*left - *begin]))
      return false;

  return true;
}

constexpr int sorted_nums[] = {1, 2, 3, 4, 5, 6, 7, 8};
constexpr int not_sorted[] = {1, 2, 1};

static_assert(is_sorted(&sorted_nums[0]));
static_assert(!is_sorted(&not_sorted[0]));

// We can even be fancy and make a one-pointer span class:

struct end_t {
  constexpr auto operator==(auto p) const { return !__builtin_constant_p(*p); }
};

template <typename T>
class one_ptr_span {
public:
  consteval one_ptr_span(const T *ptr) : data_(ptr) {};

  constexpr auto begin() const { return data_; }
  constexpr end_t end() const { return {}; }

private:
  const T *data_;
};

// Then we can use frickin' ranges:

constexpr one_ptr_span s(&sorted_nums[0]);

static_assert(std::ranges::contains(s, 2));
static_assert(!std::ranges::contains(s, 9));

// Turns out [[assume]] is a clean way to inject UB:

static_assert(__builtin_constant_p([](bool cond) {
  [[assume(cond)]];
  return 42;
}(true)));

static_assert(!__builtin_constant_p([](bool cond) {
  [[assume(cond)]];
  return 42;
}(false)));