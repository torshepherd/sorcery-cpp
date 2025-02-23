

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <utility>

static_assert(
    std::ranges::equal(std::initializer_list{2, 9, 8, 5, 3, 33, 4, 0, 10},
                       std::initializer_list{2, 9, 8, 5, 3, 33, 4, 0, 10}));
