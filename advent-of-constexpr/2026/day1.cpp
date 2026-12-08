#include <charconv>
#include <climits>
#include <ranges>
#include <string_view>
#include <type_traits>

#include "utils.h"

constexpr std::string_view example = {R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)"};

constexpr char raw_input[] = {
#embed "day1.txt" suffix(, )
    '\0'};

constexpr std::string_view input = raw_input;

// recurse until "it would not be a constant expression to evaluate one more call", then return n
constexpr int constexpr_depth = [](this auto f, int n) -> int {
  return n && __builtin_constant_p(f(0)) ? f(n + 1) : n;
}(1);

constexpr int slow(int key, int slot, int depth = constexpr_depth + 16) {
  return depth ? slow(key, slot, depth - 1) : 0;
}

consteval int count(int key, auto...) {
  int slot = 0;
  while (__builtin_constant_p(slow(key, slot)))
    ++slot;
  return slot;
}

consteval void increment(int key, int event) {
  slow(key, count(key, event, "generate"), constexpr_depth - 16);
}

static_assert([l = 0, v = 0] mutable {
  for (auto line : std::views::split(input, '\n')) {
    std::from_chars(line.begin(), line.end(), v);
    increment(v, l++);
  }
  return 1;
}());

// part 1
static_assert(399060480 == []() {
  std::array<std::pair<int, int>, 3> leaders{};
  for (size_t e = 0U; auto line : std::views::split(input, '\n')) {
    int v;
    std::from_chars(line.begin(), line.end(), v);
    std::pair<int, int> candidate{count((size_t)v, e++, "scan for most"), v};
    for (auto &leader : leaders)
      if (candidate == leader)
        break;
      else if (candidate > leader)
        std::swap(candidate, leader);
  }
  return leaders[0].second * leaders[1].second * leaders[2].second;
}());

// part 2
static_assert(539944710 == []() {
  size_t e = 0U;
  std::array<std::pair<int, int>, 3> leaders{
      {{INT_MAX, INT_MAX}, {INT_MAX, INT_MAX}, {INT_MAX, INT_MAX}}};
  std::string out;
  for (auto line : std::views::split(input, '\n')) {
    int v = 0;
    std::from_chars(line.begin(), line.end(), v);
    std::pair<int, int> candidate{count((size_t)v, e++, "scan for least"), v};
    for (auto &leader : leaders) {
      if (candidate == leader)
        break;
      if (candidate < leader)
        std::swap(candidate, leader);
    }
  }
  return leaders[0].second * leaders[1].second * leaders[2].second;
}());

// constexpr auto soln = []() {
//   size_t e = 0U;
//   std::array<std::pair<int, int>, 3> leaders{};
//   std::string out;
//   for (auto line : std::views::split(input, '\n')) {
//     int v = 0;
//     std::from_chars(line.begin(), line.end(), v);
//     std::pair<int, int> candidate{count((size_t)v, e++, "scan for most"), v};
//     for (auto &leader : leaders) {
//       if (candidate == leader)
//         break;
//       if (candidate > leader)
//         std::swap(candidate, leader);
//     }
//   }
//   return leaders;
// }();

// static_assert( // clang-format off
// 0
//     // clang-format on
//     ,
//     []() {
//       std::string out;
//       out += "part 1\n first: ";
//       out += int_to_string(soln[0].second);
//       out += ", second: ";
//       out += int_to_string(soln[1].second);
//       out += ", third: ";
//       out += int_to_string(soln[2].second);
//       out += ", combined: ";
//       out += int_to_string(soln[0].second * soln[1].second * soln[2].second);
//       return out;
//     }());

// constexpr auto soln2 = []() {
//   size_t e = 0U;
//   std::array<std::pair<int, int>, 3> leaders{
//       {{INT_MAX, INT_MAX}, {INT_MAX, INT_MAX}, {INT_MAX, INT_MAX}}};
//   std::string out;
//   for (auto line : std::views::split(input, '\n')) {
//     int v = 0;
//     std::from_chars(line.begin(), line.end(), v);
//     std::pair<int, int> candidate{count((size_t)v, e++, "scan for least"), v};
//     for (auto &leader : leaders) {
//       if (candidate == leader)
//         break;
//       if (candidate < leader)
//         std::swap(candidate, leader);
//     }
//   }
//   return leaders;
// }();

// static_assert( // clang-format off
// 0
//     // clang-format on
//     ,
//     []() {
//       std::string out;
//       out += "part 2\n first: ";
//       out += int_to_string(soln2[0].second);
//       out += ", second: ";
//       out += int_to_string(soln2[1].second);
//       out += ", third: ";
//       out += int_to_string(soln2[2].second);
//       out += ", combined: ";
//       out += int_to_string(soln2[0].second * soln2[1].second * soln2[2].second);
//       return out;
//     }());