#include <string>

#define sizeof_array(x) (sizeof(x) / sizeof(*(x)))

constexpr char source[]{
#embed "bf_programs/hello_world.bf"
};

#ifdef JMP_TABLE

constexpr auto jmp_table_interpreter() -> std::string {
  unsigned jmp[sizeof_array(source)];
  unsigned stack_buffer[1024];
  unsigned *stack = stack_buffer;
  for (unsigned i = 0; i < sizeof_array(source); ++i)
    switch (source[i]) {
      case '[': *++stack = i; break;
      case ']': jmp[i] = *stack--, jmp[jmp[i]] = i; break;
    }

  char memory[2048]{};
  char *data_ptr = memory;

  char output[2048]{};
  auto putch = [ptr = output](char c) mutable { *ptr++ = c; };

  for (unsigned i = 0; i < sizeof_array(source); ++i)
    switch (source[i]) {
      case '>': ++data_ptr; break;
      case '<': --data_ptr; break;
      case '+': ++*data_ptr; break;
      case '-': --*data_ptr; break;
      case '.': putch(*data_ptr); break;
      case ',': return "getch not implemented";
      case '[': i = !*data_ptr ? jmp[i] : i; break;
      case ']': i = *data_ptr ? jmp[i] : i; break;
    }

  return output;
}

static_assert(0, jmp_table_interpreter());

#else

constexpr auto scanning_interpreter() -> std::string {
  char memory[65536]{};
  char output[65536]{'\n'};

  auto putch = [ptr = &output[1]](char c) mutable { *ptr++ = c; };
  char *data_ptr = &memory[0];

  for (unsigned long rip = 0; rip < sizeof_array(source); ++rip)
    switch (source[rip]) {
      case '>': ++data_ptr; break;
      case '<': --data_ptr; break;
      case '+': ++*data_ptr; break;
      case '-': --*data_ptr; break;
      case '.': putch(*data_ptr); break;
      case ',': throw "getch not implemented";
      case '[':
        if (!*data_ptr)
          for (unsigned nesting = 1; nesting;)
            switch (source[++rip]) {
              case '[': ++nesting; break;
              case ']': --nesting; break;
            }
        break;
      case ']':
        if (*data_ptr)
          for (unsigned nesting = 1; nesting;)
            switch (source[--rip]) {
              case '[': --nesting; break;
              case ']': ++nesting; break;
            }
        break;
    }

  return output;
}

static_assert(0, scanning_interpreter());

#endif