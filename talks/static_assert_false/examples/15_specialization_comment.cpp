
constexpr auto word = "strawberry";

template <int i = 0, int count = 0, char current_letter = word[i]>
// How in the world does this default argument          ^~~~~~~~~
// end up in the other specializations??? 🤔
constexpr int count_rs = count_rs<i + 1, count>;

template <int i, int count>
constexpr int count_rs<i, count, '\0'> = count;
//  Magically makes its way here ^~~~

template <int i, int count>
constexpr int count_rs<i, count, 'r'> = count_rs<i + 1, count + 1>;
//  Magically makes its way here ^~~~

static_assert(count_rs<> == 3);

// template recursion + specialization = turing-complete 🤯
