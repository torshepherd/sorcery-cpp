
constexpr auto word = "strawberry";

constexpr auto count_rs(auto *begin) {
  int count = 0;
  // How does it know when to end???
  for (; __builtin_constant_p(*begin); ++begin)
    //   ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
    // "Would it be a constant expression to read this address?"
    if (*begin == 'r')
      ++count;

  return count;
}

static_assert(count_rs(&word[0]) == 3);
