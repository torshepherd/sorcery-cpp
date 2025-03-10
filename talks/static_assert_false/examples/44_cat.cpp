#include <string_view>

// compile with -DFILENAME="\"hello.txt\""

#ifndef FILENAME

// Error handling
static_assert(false, "No FILENAME provided!");

#else

constexpr const char contents[] = {
#  embed FILENAME prefix('\n', '-', '-', '-', '\n', )
    // Expands to '\n', '-', '-', '-', '\n', 0xFF, 0xEE, 0xAD, 0xBE, etc
};
constexpr std::string_view contents_view{contents, sizeof(contents)};
// Print the contents of the file to stderr
static_assert(false, //
              contents_view);

#endif
