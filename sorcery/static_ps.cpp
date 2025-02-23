#include <string>
#include <termios.h>
#define STRINGIZE(...) #__VA_ARGS__
#define STRINGIZE_VALUE_OF(...) STRINGIZE(__VA_ARGS__)

void foo() { tcsetattr(0, 0, nullptr); }
constexpr char contents[] = {
// #include "static_ps_recursive.hpp"
#embed "/dev/stdin" limit(1)
};

#error \n\n\x1b[31mThis should be red\x1b[0m

constexpr auto len = sizeof(contents);

static_assert(false,
              [] { return std::string_view(contents, sizeof(contents)); }());

constexpr char contents2[] = {
// #include "static_ps_recursive.hpp"
#embed "/dev/stdin" limit(1)
};

static_assert(false,
              [] { return std::string_view(contents2, sizeof(contents2)); }());