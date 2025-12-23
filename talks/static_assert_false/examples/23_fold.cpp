template <char... letters>
constexpr int count_rs = ((letters == 'r' ? 1 : 0) + ... + 0);
// Expands to
// (letter_0 ? 1 : 0) + (letter_1 ? 1 : 0) + ...

constexpr int number_of_rs =
    count_rs<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>;