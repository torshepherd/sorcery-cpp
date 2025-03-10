
constexpr int calculator(const char *expression) {
  char operation = '\0';
  const char *lhs_begin = expression;
  const char *lhs_end{};
  const char *rhs_begin{};
  const char *rhs_end{};
  const char *p = expression;
  for (; *p != '\0'; ++p) {
    if (*p == '+' || *p == '-' || *p == '*' || *p == '/') {
      operation = *p;
      lhs_end = p;
      rhs_begin = p + 1;
    }
  }
  rhs_end = p;

  // Turn lhs and rhs into numbers
  int lhs = 0;
  int power = 1;
  for (const char *ptr = lhs_end; ptr > lhs_begin; --ptr, power *= 10) {
    lhs += power * (*(ptr - 1) - '0');
  }

  int rhs = 0;
  power = 1;
  for (const char *ptr = rhs_end; ptr > rhs_begin; --ptr, power *= 10) {
    rhs += power * (*(ptr - 1) - '0');
  }

  switch (operation) {
    case '+': return lhs + rhs;
    case '-': return lhs - rhs;
    case '*': return lhs * rhs;
    case '/': return lhs / rhs;
    default: return 0;
  }
}

static_assert(calculator("10*2") == 20);
static_assert(calculator("2+2") == 4);
