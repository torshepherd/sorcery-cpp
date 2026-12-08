#include <array>
#include <limits>
#include <string>
#include <string_view>
#include <type_traits>

constexpr std::string int_to_string(int i) {
#define c(n)                                                                   \
  case n: return #n;
  switch (i) {
    c(0) c(1) c(2) c(3) c(4) c(5) c(6) c(7) c(8) c(9) default
        : return int_to_string(i / 10) +
          int_to_string(i % 10);
  }
#undef _
}

static_assert(int_to_string(323) == std::string("323"));