#include <algorithm>

// Lots of things are constexpr now!
constexpr int rs = std::ranges::count("strawberry", 'r');

static_assert(rs == 3);
//            ^~~~~~~
// boolean constant expression
