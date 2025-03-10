
// 'constexpr' 2nd meaning: compile-time function
constexpr int count_rs(const char *str) {
  int count = 0;
  for (const char *p = str; *p != '\0'; ++p)
    if (*p == 'r')
      ++count;

  return count;
}

static_assert(count_rs("strawberry") == 3);
