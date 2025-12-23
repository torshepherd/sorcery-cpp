// #include <climits>
// constexpr const char array[] = "hello";
// // constexpr char off_the_end = array[100];

// constexpr int nonnegative[INT_MAX] = {};

// // Corollary: We can check if an array is sorted knowing only
// //            the ptr to the start and no < or > comparisons

// constexpr bool less_than(auto a, auto b) {
//   return __builtin_constant_p(nonnegative[b - a]);
// }

// static_assert(less_than(3, 5));

// consteval auto is_sorted(auto *begin) -> bool {
//   for (auto *left = begin++; __builtin_constant_p(*begin); ++begin, ++left)
//     // if (__builtin_constant_p(nonnegative[*left - *begin])) return false;
//     if (less_than(*begin, *left)) return false;

//   return true;
// }

// constexpr int sorted_nums[] = {1, 2, 3, 4, 5, 6, 7, 8};
// constexpr int not_sorted[] = {1, 2, 1};

// static_assert(is_sorted(&sorted_nums[0]));
// static_assert(!is_sorted(&not_sorted[0]));

// consteval auto count_rs(auto *begin) -> bool {
//   int count = 0;
//   for (; __builtin_constant_p(*begin); ++begin)
//     if (*begin == 'r') ++count;

//   return count;
// }

#include <string_view>

#ifndef FILENAME
#  define FILENAME __FILE__
#endif
// Error handling
// static_assert(false, "No FILENAME provided!");
// #else
// Read the file
constexpr const char contents[] = {
#embed FILENAME // Expands to 0xFF, 0xEE, 0xAD, 0xBE, 0xEF, 0x00 etc
};
constexpr std::string_view contents_view{contents, sizeof(contents)};
// Print the contents of the file to stdout
static_assert(false, contents_view);
// #endif