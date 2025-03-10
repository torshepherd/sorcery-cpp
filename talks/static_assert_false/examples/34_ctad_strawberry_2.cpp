template <auto... pack>
struct list {};

template <int result>
struct CountRs {
  // "universal constructor", takes one of anything
  constexpr CountRs(auto) {}
  static constexpr int value = result;
};

// No r's in an empty list
CountRs(list<>) -> CountRs<0>;