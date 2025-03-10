
// compile with -DFILENAME="\"hello.txt\""

#ifndef FILENAME

// Error handling
static_assert(false, "No FILENAME provided!");

#else

static_assert(false, "Got file:");
static_assert(false, FILENAME);

#endif