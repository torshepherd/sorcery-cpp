#include <algorithm>
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunneeded-internal-declaration"

// Weak newtypes so we can overload comma,
// but also use implicit conversions yay
enum Part1 : int {};
enum Part2 : int {};
constexpr enum {} lut{};

constexpr auto operator,(decltype(lut), int c) -> int {
  return "43?1652?"[(c >> 2) & 7] - '0';
}

constexpr auto operator,(Part1 l, int r) -> Part1 {
  return Part1(l + 1 + ((lut, r) + 5 - l % 6) % 6);
}

static_assert((Part1{0},
#embed "day2.txt"
               ) == 3937);

constexpr auto operator,(Part2 l, int r) -> Part2 {
  return Part2(l + 6 +
               std::min(0, ((lut, r) + 5) % 6 //
                               - (l + 5) % 6));
}

static_assert((Part2{0},
#embed "day2.txt"
               ) == 6397);
