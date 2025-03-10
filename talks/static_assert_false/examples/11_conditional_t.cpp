template <bool B, typename IfTrue, typename Else>
struct conditional {
  using type = IfTrue;
};

// "Explicit specialization"
template <typename IfTrue, typename Else>
struct conditional<false, IfTrue, Else> {
  using type = Else;
};

constexpr auto test_t = conditional<true, int, float>::type{};
// No specialization, uses 'primary' template

constexpr auto test_f = conditional<false, int, float>::type{};
// Matches 'false' specialization, uses that template instead

// conditional_t is just sugar
template <bool B, typename IfTrue, typename Else>
using conditional_t = typename conditional<B, IfTrue, Else>::type;