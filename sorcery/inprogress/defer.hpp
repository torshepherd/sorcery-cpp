#pragma once

#include "../scope_exit.hpp"

#include <csetjmp>

#define MERGE_(a, b) a##b
#define LABEL_1_(a) MERGE_(unique_name_1_, a)
#define LABEL_2_(a) MERGE_(unique_name_2_, a)
#define LABEL_3_(a) MERGE_(unique_name_3_, a)
#define UNIQUE_NAME_1 LABEL_1_(__LINE__)
#define UNIQUE_NAME_2 LABEL_2_(__LINE__)
#define UNIQUE_NAME_3 LABEL_3_(__LINE__)

// Usage:
// defer std::cout << "This will be called at the end!\n";

struct make_scope_exit_impl {
  template <typename Fn> auto operator->*(Fn const &fn) const {
    return scope_exit(fn);
  }
};

#define defer_block auto UNIQUE_NAME_1 = make_scope_exit_impl{}->*[&]

#define defer                                                                  \
  std::cout << "Before setting the jmp buffers\n";                             \
  std::jmp_buf UNIQUE_NAME_2;                                                  \
  std::jmp_buf UNIQUE_NAME_3;                                                  \
  defer_block {                                                                \
    std::cout << "Beginning of defer block\n";                                 \
    std::longjmp(UNIQUE_NAME_2, 1);                                            \
    std::cout << "After longjmp\n";                                            \
    setjmp(UNIQUE_NAME_3);                                                     \
    std::cout << "After setjmp\n";                                             \
  };                                                                           \
  for (; setjmp(UNIQUE_NAME_2); [&] {                                          \
         std::cout << "Before return longjmp\n";                               \
         std::longjmp(UNIQUE_NAME_3, 1);                                       \
       }())

// #include <iostream>
// int main() {
//   int i = 1;

//   defer_block {
//     std::cout << "in block: ";
//     std::cout << i;
//     std::cout << "\n";
//   };

//   //   defer std::cout << "Just a single statement! " << i << "\n";
//   std::jmp_buf unique_name_1_31;
//   std::jmp_buf unique_name_2_31;
//   defer_block {
//     std::longjmp(unique_name_1_31, 1);
//     setjmp(unique_name_2_31);
//   };
//   for (; setjmp(unique_name_1_31); std::longjmp(unique_name_2_31, 1))
//     std::cout << "Just a single statement! " << i << "\n";

//   i = 3;
// }
