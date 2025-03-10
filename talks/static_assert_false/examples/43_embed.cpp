
// compile with -DFILENAME="\"hello.txt\""

#ifndef FILENAME

// Error handling
static_assert(false, "No FILENAME provided!");

#else

constexpr const char contents[] = {
#  embed FILENAME prefix('\n', '-', '-', '-', '\n', )
    // Expands to '\n', '-', '-', '-', '\n', 0xFF, 0xEE, 0xAD, 0xBE, etc
};
static_assert(false, //
              "\nBut how can we print it?");

#endif
