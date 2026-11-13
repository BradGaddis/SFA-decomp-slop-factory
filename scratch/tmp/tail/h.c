#include "types.h"
s32 f1(u32 *base) {
    u32 *p = &base[1];
    s32 i = 1;
    if (p[0] == 0) return 0;
    if (*++p == 0) return 1;
    if (*++p == 0) return 2;
    if (*++p == 0) return 3;
    return -1;
}
