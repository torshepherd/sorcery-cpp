#include <type_traits>

// More convenient version of std::integral_constant
template <auto v>
struct constant {
  static constexpr auto value = v;
};

constexpr auto word = "strawberry";

template <char letter, int i = 0, int count = 0>
struct count_letter {
  static constexpr int value = std::conditional_t<
      (word[i] == '\0'),
      // if true:
      constant<count>,
      // else (only instantiated if word[i] != '\0'):
      count_letter<letter, i + 1, count + (word[i] == letter ? 1 : 0)> //
      >::value;
};

constexpr int count_strawberry = count_letter<'r'>::value;

// recursive templates + conditional_t = turing-complete
