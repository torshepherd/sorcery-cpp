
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
