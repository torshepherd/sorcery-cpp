
// Base case, when one letter is left
template <char first>
constexpr int count_rs() {
  return (first == 'r' ? 1 : 0);
}

// When there are 2+ letters left this will be chosen
template <char first, char second, char... letters>
constexpr int count_rs() {
  return count_rs<first>() + count_rs<second, letters...>();
}

constexpr int number_of_rs =
    count_rs<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>();
