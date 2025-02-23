#include <boost/preprocessor/slot/counter.hpp>

#if __INCLUDE_LEVEL__ > 4

// clang-format off
#define PROC_PATH STRINGIZE_VALUE_OF(/proc/BOOST_PP_COUNTER/stat)
#if __has_embed(PROC_PATH)
// clang-format on
#embed PROC_PATH suffix(, )
#endif

#include BOOST_PP_UPDATE_COUNTER()

#else
#include "static_ps_recursive.hpp"
//
#include "static_ps_recursive.hpp"
//
#include "static_ps_recursive.hpp"
//
#include "static_ps_recursive.hpp"
#endif