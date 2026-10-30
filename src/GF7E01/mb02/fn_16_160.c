#include "types.h"

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8001FF58(u32, void *);
extern void fn_16_1B8(void);
extern void fn_16_2458(void);
extern u8 lbl_802B2900[0x80];

void fn_16_160(void *arg) {
    u8 *p;

    p = fn_8003D1D4(lbl_802B2900, arg, -1, 0x400);
    if (p != 0) {
        *(void **)(p + 0x28) = (void *)fn_16_1B8;
        fn_8001FF58(0x97, (void *)fn_16_2458);
    }
}
