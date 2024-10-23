#pragma once

struct Test {
  int a;
  bool b;
  int c;
  bool d;
};

constexpr Test t{};

static_assert(__datasizeof(Test) != sizeof(Test));