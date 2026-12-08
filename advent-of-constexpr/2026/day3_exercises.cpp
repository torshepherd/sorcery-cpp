using U = unsigned _BitInt(30);

constexpr auto a = 2;
constexpr auto b = 1;
constexpr auto stride = 6;

static_assert(U(1u << +1) == 0b000000'000000'000000'000000'000010);
static_assert(U(1u << +9) == 0b000000'000000'000000'001000'000000);
static_assert(U(1u << 12) == 0b000000'000000'000001'000000'000000);
static_assert(U(1u << 20) == 0b000000'000100'000000'000000'000000);

constexpr U forest = (1u << b) | (1u << (b + a + (b * stride))) |
                     (1u << (a * stride)) |
                     (1u << (b + (a + b * stride) + (-b + a * stride)));

static_assert(forest == 0b000000'000100'000001'001000'000010);
static_assert(forest << (a) == 0b000000'010000'000100'100000'001000);
static_assert(forest << (a + b * stride) ==
              0b010000'000100'100000'001000'000000);

static_assert(forest << (-b + a * stride) ==
              0b000000'100100'000001'000000'000000);
// --------------------^ leftmost 1 needs to be masked out?

static_assert(forest << (-b + a * stride + a + b * stride) ==
              0b010000'000100'000000'000000'000000);

constexpr U intersection = forest & forest << (a + b * stride) &
                           forest << (-b + a * stride) &
                           forest << (-b + a * stride + a + b * stride);

static_assert(intersection == (1u << 20));

constexpr auto repeat = [](int count, int spacing) {
  using uint200_t = unsigned _BitInt(200);
  return ((uint200_t{1} << (count * spacing)) - 1) /
         ((uint200_t{1} << spacing) - 1);
};

static_assert(repeat(1, 5) == 1);
static_assert(repeat(4, 1) == 0b1111);
static_assert(repeat(4, 5) == 0x8421);
static_assert(__builtin_popcountg(repeat(10, 7)) == 10);

static_assert(repeat(3, 4) * repeat(2, 15) == 0b000000100010001000000100010001);
static_assert(repeat(3, 4) * repeat(2, 7) == 0b1000100110010001);
static_assert(repeat(3, 4) * repeat(2, 8) == 0b10001001000010001);

// Exercise 3:

constexpr U payload = 0b10101;

using U2 = unsigned _BitInt(64);

constexpr U2 unshifted = payload * repeat(3, 8) * repeat(2, 32);

// Unshifted broadcast — three tiles per group, two groups, tile spacing 8, group spacing 32:
static_assert(unshifted == 0x00151515'00151515);

constexpr U2 shifted = payload * repeat(3, 10) * repeat(2, 33);

constexpr auto broadcast = [](U2 payload, int dx, int dy) {
  return payload * (repeat(3, 8 + dx) * repeat(2, 32 + dy));
};

static_assert(broadcast(payload, 0, 0) == unshifted);
static_assert(broadcast(payload, 2, 1) == shifted);

// Progressively shifted broadcast — additional 2 bits per tile and 1 bit per group:
static_assert(shifted == 0x02a0a82a'01505415);
static_assert(__builtin_popcountg(shifted) == 18);

// And if you want more granular checks to help debug:
static_assert(((shifted >> 0) & 0xff) == 0b10101);
static_assert(((shifted >> 10) & 0xff) == 0b10101);
static_assert(((shifted >> 20) & 0xff) == 0b10101);
static_assert(((shifted >> 33) & 0xff) == 0b10101);
static_assert(((shifted >> 43) & 0xff) == 0b10101);
static_assert(((shifted >> 53) & 0xff) == 0b10101);

// Exercise 4:

constexpr U2 payload2 = 0xff;

static_assert(__builtin_popcountg(result2) == 48);

// exercise 5:

constexpr auto mask = [](int a, int b) { b + a };

static_assert(mask(2, 1) ==
              ((1u << 20) | (1u << 21) | (1u << 26) | (1u << 27)));