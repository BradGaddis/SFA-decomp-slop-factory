#include "types.h"

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_15_1D8(void);
extern void fn_15_1B4(void);
extern u8 lbl_802B2900[0x80];

void fn_15_160(void *arg) {
    u8 *p;

    p = fn_8003D1D4(lbl_802B2900, arg, -1, 0x38);
    if (p != 0) {
        *(void **)(p + 0x20) = (void *)fn_15_1D8;
        *(void **)(p + 0x28) = (void *)fn_15_1B4;
    }
}
