template <int>
struct cell;

template <int I>
concept Fresh = requires { sizeof(cell<I>); };

// Populate the cache.
static_assert(!Fresh<3>);
static_assert(!Fresh<7>);

// Seal the storage.
template <int>
struct cell {};

// Read the cache.
static_assert(!Fresh<3>);
static_assert(!Fresh<7>);
static_assert(Fresh<4>);
static_assert(Fresh<8>);