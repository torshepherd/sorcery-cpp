#include <cstdint>

// Box-drawing chars: ─│╭╮╯╰

struct u4x16_t {
  consteval u4x16_t(uint64_t d) : data(d) {}
  consteval operator uint64_t() const { return data; }
  uint64_t data;

  //! Isolate and shift one nibble in the grid.
  //! Returns a grid of all 0s except for dst,
  //!   which contains the contents of original nibble src
  consteval u4x16_t shift_nibble(uint8_t dst, uint8_t src) const {
    return ((data >> 4 * (15 - src) & 0xF) << 4 * (15 - dst));
  }

  //! Transpose 64-bit matrix of nibbles
  //!
  //! Ex: 0x1234567890ABCDEF
  //!
  //! Interpreted as:
  //!   1234
  //!   5678
  //!   90AB
  //!   CDEF
  //!
  //! Transposed:
  //!   159C
  //!   260D
  //!   37AE
  //!   48BF
  //!
  //! -> 0x159C260D37AE48BF
  consteval u4x16_t t() const {
    return shift_nibble(0, 0) | shift_nibble(1, 4) | shift_nibble(2, 8) |
           shift_nibble(3, 12) | shift_nibble(4, 1) | shift_nibble(5, 5) |
           shift_nibble(6, 9) | shift_nibble(7, 13) | shift_nibble(8, 2) |
           shift_nibble(9, 6) | shift_nibble(10, 10) | shift_nibble(11, 14) |
           shift_nibble(12, 3) | shift_nibble(13, 7) | shift_nibble(14, 11) |
           shift_nibble(15, 15);
  }

  //! Vertical-flip 64-bit matrix of nibbles
  //!
  //! Ex: 0x1234567890ABCDEF
  //!
  //! Interpreted as:
  //!   1234
  //!   5678
  //!   90AB
  //!   CDEF
  //!
  //! Flipped:
  //!   CDEF
  //!   90AB
  //!   5678
  //!   1234
  //!
  //! -> 0xCDEF90AB56781234
  consteval u4x16_t flip() const {
    return shift_nibble(12, 0) | shift_nibble(13, 1) | shift_nibble(14, 2) |
           shift_nibble(15, 3) | shift_nibble(8, 4) | shift_nibble(9, 5) |
           shift_nibble(10, 6) | shift_nibble(11, 7) | shift_nibble(0, 12) |
           shift_nibble(1, 13) | shift_nibble(2, 14) | shift_nibble(3, 15) |
           shift_nibble(4, 8) | shift_nibble(5, 9) | shift_nibble(6, 10) |
           shift_nibble(7, 11);
  }
};

static_assert(u4x16_t{0x1234567890ABCDEF}.shift_nibble(0, 15) ==
              0xF000000000000000);
static_assert(u4x16_t{0x1234567890ABCDEF}.shift_nibble(15, 0) ==
              0xF000000000000000);

// Flip test — per your example
static_assert(u4x16_t{0x1234567890ABCDEF}.flip() == 0xCDEF90AB56781234);

// Identity test — flip twice should give original
static_assert(u4x16_t{0x1234567890ABCDEF}.flip().flip() == 0x1234567890ABCDEF);

// Transpose 64-bit matrix of nibbles
//
// Ex: 0x1234567890ABCDEF
//
// Interpreted as:
//   1234
//   5678
//   90AB
//   CDEF
//
// Transposed:
//   159C
//   260D
//   37AE
//   48BF
//
// -> 0x159C260D37AE48BF
consteval uint64_t transpose_nibbles(uint64_t grid) {
  auto nibble = [&](auto dst, auto src) {
    return ((grid >> 4 * (15 - src) & 0xF) << 4 * (15 - dst));
  };
  return nibble(0, 0) | nibble(1, 4) | nibble(2, 8) | nibble(3, 12) |    //
         nibble(4, 1) | nibble(5, 5) | nibble(6, 9) | nibble(7, 13) |    //
         nibble(8, 2) | nibble(9, 6) | nibble(10, 10) | nibble(11, 14) | //
         nibble(12, 3) | nibble(13, 7) | nibble(14, 11) | nibble(15, 15);
}

// Vertical-flip 64-bit matrix of nibbles
//
// Ex: 0x1234567890ABCDEF
//
// Interpreted as:
//   1234
//   5678
//   90AB
//   CDEF
//
// Flipped:
//   CDEF
//   90AB
//   5678
//   1234
//
// -> 0xCDEF90AB56781234
? ? ?

    // Static tests
    static_assert(transpose_nibbles(0x1234567890ABCDEF) == 0x159C260D37AE48BF,
                  "Transpose failed for input 1");
static_assert(transpose_nibbles(0x0000000000000000) == 0x0000000000000000,
              "All zero input failed");
static_assert(transpose_nibbles(0xFFFFFFFFFFFFFFFF) == 0xFFFFFFFFFFFFFFFF,
              "All ones input failed");
static_assert(transpose_nibbles(0x1111222233334444) == 0x1234123412341234,
              "Pattern 1 failed");
static_assert(transpose_nibbles(0x0123456789ABCDEF) == 0x048C159D26AE37BF,
              "Pattern 2 failed");
static_assert(transpose_nibbles(0x000F000F000F000F) == 0x000000000000FFFF,
              "Vertical stripes");
static_assert(transpose_nibbles(0x0123012301230123) == 0x0000111122223333,
              "Descending diagonal pattern");
static_assert(transpose_nibbles(0xF0F0F0F0F0F0F0F0) == 0xFFFF0000FFFF0000,
              "Alternating bits pattern");
