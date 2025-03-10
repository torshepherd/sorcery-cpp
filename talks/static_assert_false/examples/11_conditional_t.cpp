
template <bool B, typename IfTrue, typename Else>
struct conditional {
  using type = IfTrue;
};

// "Partial specialization"
template <typename IfTrue, typename Else>
struct conditional<false, IfTrue, Else> {
  using type = Else;
};

auto test_t = conditional<true, int, float>::type{};
// No specialization, uses 'primary' template

auto test_f = conditional<false, int, float>::type{};
// Matches 'false' specialization, uses that template instead

// conditional_t is just sugar
template <bool B, typename IfTrue, typename Else>
using conditional_t = typename conditional<B, IfTrue, Else>::type;
