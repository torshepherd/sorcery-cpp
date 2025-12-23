#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string_view>
#include <type_traits>

auto rng = [](uint8_t seed) {
  return "220321212212223003110121031211310332200312011010030211021301111220232"
         "021301200300212022020011022032122013303332301020101322313222312122200"
         "012013122212101132300102131112203122312011300232031132033020233231230"
         "3010113131013101021323222100213302021320312310033"[seed] -
         '0';
};
auto mask = [](const uint32_t in) -> uint32_t {
  return not not(in bitand 0xFF000000) * 0xFF << 24 bitor
         not not(in bitand 0x00FF0000) * 0xFF << 16 bitor
         not not(in bitand 0x0000FF00) * 0xFF << 8 bitor
         not not(in & 0x000000FF) * 0xFF;
};
auto select_4x4 = [](const uint32_t mask, const uint32_t if_row,
                     const uint32_t else_row) -> uint32_t {
  return (if_row bitand mask) bitor (else_row bitand compl mask);
};

// 1234
// 5678
// 90AB
// CDEF

template <typename T, size_t N>
concept bytes_wide = (sizeof(T) == N);

struct swar128 {
  template <typename to_t>
  consteval auto as(this bytes_wide<16> auto self) {
    return std::bit_cast<to_t>(self);
  }
  consteval auto &operator[](this bytes_wide<16> auto &self, size_t i) {
    return self.data[i];
  }
};

struct u32x4_t : swar128 {
  uint32_t data[4];

  consteval u32x4_t flip() const {
    return {.data = {
                data[3],
                data[2],
                data[1],
                data[0],
            }};
  }
};

struct u64x2_t : swar128 {
  uint64_t data[2];
  consteval bool operator==(const u64x2_t &other) const {
    return !((data[0] ^ other.data[0]) | (data[1] ^ other.data[1]));
  }

  consteval bool empty() const { return !(data[0] | data[1]); }
  consteval bool full() const {
    auto rows = as<u32x4_t>();
    return !!(mask(rows[0]) & mask(rows[1]) & mask(rows[2]) & mask(rows[3]));
  }
};

struct u8x16_t : swar128 {
  uint8_t data[16];

  consteval u8x16_t flip() const { return as<u32x4_t>().flip().as<u8x16_t>(); }

  consteval u8x16_t t() const {
    return {.data = {
                data[0],
                data[4],
                data[8],
                data[12],
                data[1],
                data[5],
                data[9],
                data[3],
                data[2],
                data[6],
                data[10],
                data[14],
                data[3],
                data[7],
                data[11],
                data[15],
            }};
  }

  consteval u8x16_t combine_rows(size_t dst, size_t src) const {
    u32x4_t rows = as<u32x4_t>();
    uint32_t is_dst_zero = ~mask(rows[dst]);
    uint32_t is_dst_equal = ~mask(rows[dst] ^ rows[src]);
    rows[dst] =
        select_4x4(is_dst_zero, rows[src],
                   select_4x4(is_dst_equal, rows[dst] + 0x01010101, rows[dst]));
    rows[src] = select_4x4(is_dst_zero | is_dst_equal, 0, rows[src]);
    return rows.as<u8x16_t>();
  }

  consteval u8x16_t combine_up() const {
    return combine_rows(0, 1)
        .combine_rows(1, 2)
        .combine_rows(0, 1)
        .combine_rows(2, 3)
        .combine_rows(1, 2)
        .combine_rows(0, 1);
  }

  consteval u8x16_t step(char move) const {
    switch (move) {
      case 'w': return combine_up();
      case 'a': return t().combine_up().t();
      case 's': return flip().combine_up().flip();
      case 'd': return t().flip().combine_up().flip().t();
      default: __builtin_unreachable();
    }
  }
};

template <u8x16_t b, uint8_t index = 0>
struct disp {
  static constexpr auto ______ = 0;
  auto operator()(size_t = ______) const requires(b[index] == 0) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x0002) const requires(b[index] == 1) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x0004) const requires(b[index] == 2) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x0008) const requires(b[index] == 3) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x0016) const requires(b[index] == 4) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x0032) const requires(b[index] == 5) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x0064) const requires(b[index] == 6) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x0128) const requires(b[index] == 7) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x0256) const requires(b[index] == 8) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x0512) const requires(b[index] == 9) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x1024) const requires(b[index] == 10) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x2048) const requires(b[index] == 11) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x4096) const requires(b[index] == 12) {
    return disp<b, index + 1>();
  }
  auto operator()(size_t = 0x8192) const requires(b[index] == 13) {
    return disp<b, index + 1>();
  }
};

auto board = [](const std::string_view moves) {
  u8x16_t board{};
  uint8_t seed = 0;

  auto try_spawn_block = [&](this auto try_again) {
    if (!board.as<u64x2_t>().empty()) return;

    int row = rng(seed++), col = rng(seed++);
    if (board[row * 4 + col] != 0) return try_again();
    board[row * 4 + col] = rng(seed++) % 2 + 1;
  };

  try_spawn_block();
  for (char move : moves) {
    const auto last_board = board;
    board = board.step(move);
    if (last_board.as<u64x2_t>() != board.as<u64x2_t>()) try_spawn_block();
  }

  return board;
};

auto _() {
  // clang-format off
  disp<board("w")>()

    ()()()()
    ()()()()
    ()()()()
    ()()()()

      // clang-format on
      ;
}

// constexpr std::string disp(size_t row) {
//   size_t board[16]{};
//   auto try_combine = [&](size_t from, size_t into) {
//     if (board[into] == 0) {
//       board[into] = board[from];
//       board[from] = 0;
//     } else if (board[into] == board[from]) {
//       board[into]++;
//       board[from] = 0;
//     }
//   };
//   for (char move : moves) {
//     for (size_t i = 0; i < 16; ++i)
//       switch (move) {
//         case 'w':
//           if (i > 3)
//             try_combine(i, i - 4);
//           break;
//         case 'a':
//           if (i % 4 > 0)
//             try_combine(i, i - 1);
//           break;
//         case 's':
//           if (i < 12)
//             try_combine(i, i + 4);
//           break;
//         case 'd':
//           if (i % 4 < 4)
//             try_combine(i, i + 1);
//           break;
//       }

//     // spawn a new block
//   }

//   char out[] = "xxxx xxxx xxxx xxxx";
//   for (size_t col = 4 * row; col < 4 * (row + 1); ++col) {
//     size_t digits = 2UZ << board[col];
//     for (size_t rit = (col * 5) + 3; rit != (col * 5) - 1; --rit, digits /= 10)
//       digits[rit] = char('0' + char(digits % 10));
//   };
//   return out;
// }

// static_assert(0, disp(0));
// static_assert(0, disp(1));
// static_assert(0, disp(2));
// static_assert(0, disp(3));
