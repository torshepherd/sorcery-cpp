
inline constexpr int nonnegative[__INT_MAX__] = {};

consteval auto is_sorted(auto *begin) -> bool {
  for (auto *left = begin++; __builtin_constant_p(*begin); ++begin, ++left)
    if (__builtin_constant_p(nonnegative[*left - *begin]))
      return false;

  return true;
}

constexpr int sorted_nums[] = {1, 2, 3, 4, 5, 6, 7, 8};
constexpr int not_sorted[] = {1, 2, 1};

static_assert(is_sorted(&sorted_nums[0]));
static_assert(!is_sorted(&not_sorted[0]));

// Is-sorted with
// - no comparisons
// - no bounds checks
// 🤯
