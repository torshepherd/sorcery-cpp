
// Hover over running_pids ~= 'ps'
constexpr int running_pids[] = {
#if __has_embed("/proc/0/stat")
    0,
#endif
#if __has_embed("/proc/1/stat")
    1,
#endif
#if __has_embed("/proc/2/stat")
    2,
#endif
#if __has_embed("/proc/3/stat")
    3,
#endif
#if __has_embed("/proc/4/stat")
    4,
#endif
#if __has_embed("/proc/5/stat")
    5,
#endif
#if __has_embed("/proc/6/stat")
    6,
#endif
#if __has_embed("/proc/7/stat")
    7,
#endif
#if __has_embed("/proc/8/stat")
    8,
#endif
#if __has_embed("/proc/9/stat")
    9,
#endif
#if __has_embed("/proc/10/stat")
    10,
#endif
#if __has_embed("/proc/11/stat")
    11,
#endif
#if __has_embed("/proc/12/stat")
    12,
#endif
#if __has_embed("/proc/13/stat")
    13,
#endif
#if __has_embed("/proc/14/stat")
    14,
#endif
#if __has_embed("/proc/15/stat")
    15,
#endif
#if __has_embed("/proc/16/stat")
    16,
#endif
#if __has_embed("/proc/17/stat")
    17,
#endif
#if __has_embed("/proc/18/stat")
    18,
#endif
#if __has_embed("/proc/19/stat")
    19,
#endif
};
