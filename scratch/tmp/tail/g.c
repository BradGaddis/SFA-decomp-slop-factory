#include "types.h"
extern void k(void);
s32 f1(u32 *base) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (base[i] == 0) return i;
    }
    return -1;
}
s32 f2(u32 *base) {
    u32 *p = base;
    s32 i;
    for (i = 0; i < 8; i++, p++) {
        if (*p == 0) return i;
    }
    return -1;
}
