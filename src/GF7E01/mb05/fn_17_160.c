#include "types.h"

extern void *fn_8005EB9C(s32);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_17_1FC(void);
extern void fn_17_1D8(void);
extern u8 lbl_802B2900[];
extern void *lbl_17_bss_260;

void fn_17_160(u8 *p) {
    void *q = fn_8005EB9C(1);
    u8 *r;
    lbl_17_bss_260 = q;
    if (q != 0) {
        r = fn_8003D1D4(lbl_802B2900, p, -1, 0x38);
        if (r != 0) {
            *(void **)(r + 0x20) = fn_17_1FC;
            *(void **)(r + 0x28) = fn_17_1D8;
        }
    }
}
