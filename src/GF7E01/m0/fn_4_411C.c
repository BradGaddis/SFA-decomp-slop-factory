#include "types.h"

extern u8 lbl_802B2900[];
extern u8 *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_80101F78(s32, s32);
extern void fn_4_4198(void);

void fn_4_411C(s32 a, s32 b) {
    u8 *o;

    o = fn_8003D1D4(lbl_802B2900, a, -1, 0x400);
    if (o != NULL) {
        *(u16 *)(o + 0x38) = b;
        *(u16 *)(o + 0x3A) = b;
        *(u32 *)(o + 0x3C) = 0;
        *(s32 *)(o + 0x40) = -1;
        *(void **)(o + 0x20) = (void *)fn_4_4198;
        fn_80101F78(b, 0);
    }
}
