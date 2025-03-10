
// Templates make things generic

// classes/structs
template <typename T>
struct my_vector {
  T *begin;
  T *end;
};

// functions
template <typename T>
constexpr T add(T a, T b) {
  return a + b;
}

// heck, even variables
template <typename T>
constexpr T two = T{2};

// The above are not classes/functions/variables.
// The instantions here are:
static_assert(add<int>(two<int>, two<int>) == 4);
