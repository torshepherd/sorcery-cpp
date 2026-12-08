#include <algorithm>
#include <bit>

// namespace part1 {

// constexpr auto N = std::bit_ceil(sizeof((unsigned char[]){
// #embed "day3.txt"
// }));

// constexpr unsigned char [[clang::ext_vector_type(N)]] input = {
// #embed "day3.txt"
// };

// constexpr auto forest = __builtin_bit_cast(
//     unsigned _BitInt(N),
//     __builtin_convertvector(input == '#', bool [[clang::ext_vector_type(N)]]));

// constexpr auto newlines = __builtin_bit_cast(
//     unsigned _BitInt(N),
//     __builtin_convertvector(input == '\n', bool [[clang::ext_vector_type(N)]]));

// constexpr int stride = __builtin_ctzg(newlines) + 1;
// constexpr int width = stride - 1;
// constexpr int height = __builtin_popcountg(newlines) + 1;

// constexpr int G = stride * height; // 20,022
// constexpr int K = width - 1;       // 140

// static_assert(stride == 142);
// static_assert(width == 141);
// static_assert(height == 141);
// static_assert(__builtin_popcountg(forest) == 1258);

// using U = unsigned _BitInt(G *K);
// using Tile = unsigned _BitInt(G);

// constexpr auto row_starts = ~Tile{0} / ((Tile{1} << stride) - 1);

// static_assert(__builtin_popcountg(row_starts) == height);

// constexpr auto shifted = [](U payload, int delta) {
//   int S = G + delta;
//   U top = U{1} << ((K - 1) * S);
//   U multiplier = (top - 1) / ((U{1} << S) - 1) | top;
//   return (multiplier * payload) << delta;
// };

// constexpr U original = shifted(forest, 0);
// static_assert(__builtin_popcountg(original) == K * __builtin_popcountg(forest));
// constexpr U horizontal = shifted(forest, 1);
// constexpr U vertical = shifted(forest, stride);
// constexpr U diagonal = shifted(forest, stride + 1);

// constexpr U vertical_boundaries = shifted(1, stride);
// static_assert(__builtin_popcountg(vertical_boundaries) == K);
// static_assert(__builtin_ctzg(vertical_boundaries) == stride);
// constexpr U row_boundaries = shifted(row_starts, 0);
// constexpr U shifted_row_boundaries = shifted(row_starts, 1);

// constexpr U valid = ~((shifted_row_boundaries - row_boundaries) |
//                       (vertical_boundaries - shifted(1, 0)));

// constexpr U candidates = original & horizontal & vertical & diagonal;
// static_assert(292 == __builtin_popcountg(candidates & valid));

// } // namespace part1

// namespace part2 {

// constexpr int K = width < height ? width - 1 : height - 1;
// constexpr int G = stride * height;
// constexpr int H = (K + 1) * G;

// using U = unsigned _BitInt(K *H);

// constexpr U repeat(int count, int spacing) {
//   U top = U{1} << ((count - 1) * spacing);
//   return ((top - 1) / ((U{1} << spacing) - 1)) | top;
// }

// constexpr U broadcast(U payload, int da, int db) {
//   return (payload * (repeat(K, G + da) * repeat(K, H + db))) << da;
// }

// constexpr U shapes = (repeat(K, H - G) << (K * G)) - repeat(K, H);

// constexpr U horizontal_mask() {
//   U rows = repeat(height, stride);
//   U left = broadcast(rows, 1, 0) & shapes;
//   U right = (broadcast(rows, 0, -1) << width) & shapes;
//   return right - left;
// }

// constexpr U vertical_mask() {
//   U bottom = (broadcast(1, 0, 0) & shapes) << G;
//   U top = broadcast(1, stride, stride) & shapes;
//   return bottom - top;
// }

// static_assert(1021 ==
//               __builtin_popcountg(broadcast(forest, 0, 0) &
//                                   broadcast(forest, 1, stride) &
//                                   broadcast(forest, stride, -1) &
//                                   broadcast(forest, stride + 1, stride - 1) &
//                                   horizontal_mask() & vertical_mask()));

// } // namespace part2

namespace part2 {

constexpr auto N = std::bit_ceil(sizeof((unsigned char[]){
#embed "day3.txt"
}));

constexpr unsigned char [[clang::ext_vector_type(N)]] input = {
#embed "day3.txt"
};

constexpr auto forest = __builtin_bit_cast(
    unsigned _BitInt(N),
    __builtin_convertvector(input == '#', bool [[clang::ext_vector_type(N)]]));

constexpr auto newlines = __builtin_bit_cast(
    unsigned _BitInt(N),
    __builtin_convertvector(input == '\n', bool [[clang::ext_vector_type(N)]]));

constexpr int stride = __builtin_ctzg(newlines) + 1;
constexpr int width = stride - 1;
constexpr int height = __builtin_popcountg(newlines) + 1;

constexpr int K = std::min(width, height) - 1;
constexpr int G = stride * height;
constexpr int H = (K + 1) * G;
constexpr int W = K * (H + stride);

using uint20022_t = unsigned _BitInt(G);
using uint2823102_t = unsigned _BitInt(H);
using uint395254160_t = unsigned _BitInt(W);

template <int N>
constexpr auto repeat(unsigned _BitInt(N) zero, int count, int spacing) {
  return (~zero >> (N - count * spacing)) / (~zero >> (N - spacing));
}

constexpr uint395254160_t broadcast(uint2823102_t payload, int da, int db) {
  return uint395254160_t((payload * repeat(uint2823102_t(0), K, G + da))
                         << da) *
         repeat(uint395254160_t(0), K, H + db);
}

constexpr auto rows = repeat(uint20022_t(0), height, stride);

constexpr uint395254160_t shapes =
    (repeat(uint395254160_t(0), K, H - G) << (K * G)) -
    repeat(uint395254160_t(0), K, H);

constexpr uint395254160_t horizontal =
    (broadcast(uint2823102_t(rows) << width, 0, -1) & shapes) -
    (broadcast(rows, 1, 0) & shapes);

constexpr uint395254160_t vertical = ((broadcast(1, 0, 0) & shapes) << G) -
                                     (broadcast(1, stride, stride) & shapes);

static_assert("part 2" &&
              1021 == __builtin_popcountg(horizontal & vertical &
                                          broadcast(forest, 0, 0) &
                                          broadcast(forest, 1, stride) &
                                          broadcast(forest, stride, -1) &
                                          broadcast(forest, stride + 1,
                                                    stride - 1)));

} // namespace part2
