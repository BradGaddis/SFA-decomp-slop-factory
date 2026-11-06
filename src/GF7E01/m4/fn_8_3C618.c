#include "types.h"

extern void fn_8_4A4F0(void *, void *, void *, void *);

void *fn_8_3C618(void *a, u8 *b) {
    u8 spC[4];
    volatile u8 sp8;
    if (a != b) {
        u8 *p8;
        s32 n;
        u8 t;
        t = sp8;
        p8 = *(u8 **)(b + 8);
        n = *(s32 *)(b + 4);
        spC[0] = t;
        fn_8_4A4F0(a, p8, p8 + n * 4, spC);
    }

    return a;
}
