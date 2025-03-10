
constexpr int nonnegative[__INT_MAX__] = {};

static_assert(__builtin_constant_p(nonnegative[0]));
//                                 ^~~~~~~~~~~~~~
//                              Constant expression

static_assert(!__builtin_constant_p(nonnegative[-1]));
//                                  ^~~~~~~~~~~~~~
//                                        UB!
