
constexpr auto word = "strawberry";

template <char letter, int i = 0, int count = 0>
struct count_letter {
  static constexpr int value = /* What goes here? */ 0;
};

constexpr int count_strawberry = count_letter<'r'>::value;
