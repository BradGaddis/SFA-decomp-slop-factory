#include "types.h"
s32 f1(u32 *base) {
    u32 *p = base;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (*p == 0) break;
        p = p + 1;
    }
    return i;
}
s32 f2(u32 *base) {
    u32 *p = base;
    s32 i = 0;
    while (1) {
        if (*p == 0) return i;
        p++;
        i++;
        if (i >= 4) break;
    }
    return -1;
}
s32 f3(u32 *base) {
    u32 *p;
    if (base[0] == 0) return 0;
    p = &base[1];
    if (*p == 0) return 1;
    p++;
    if (*p == 0) return 2;
    p++;
    if (*p == 0) return 3;
    return -1;
}
