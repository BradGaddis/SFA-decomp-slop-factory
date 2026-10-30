#include "types.h"
extern void *fn_8005EB9C(u32);
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_18_1E8(void);
extern u32 lbl_18_bss_260;
extern u8 lbl_802B2900[0x80];
u8 *fn_18_164(void *a, u32 b) {
    u8 *q;
    u8 *p;

    q = fn_8005EB9C(2);
    lbl_18_bss_260 = (u32)q;
    if (q != 0 && (p = fn_8003D1D4(lbl_802B2900, a, -1, 0x3C)) != 0) {
        *(void **)(p + 0x20) = (void *)fn_18_1E8;
        *(u32 *)(p + 0x38) = b;
        return p;
    }
    return 0;
}
