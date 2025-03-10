
constexpr auto word = "strawberry";

template <char letter, int i = 0, int count = 0>
struct count_letter {
  static constexpr int value =
      (word[i] == '\0')
          ? count
          : (word[i] == letter ? count_letter<letter, i + 1, count + 1>::value
                               : count_letter<letter, i + 1, count>::value);
};

constexpr int count_strawberry = count_letter<'r'>::value;
