
constexpr auto word = "strawberry";

template <int i = 0, int count = 0, char current_letter = word[i]>
constexpr int count_rs = count_rs<i + 1, count>;
