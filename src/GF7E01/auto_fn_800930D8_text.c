#include "types.h"

extern u8 lbl_802CAFF0[];
extern void fn_80014538(u8 *dst, u8 *a, u8 *b);
extern void fn_80011CCC(u8 *a, u8 *b);
extern void fn_8015D214(s32 a);
extern void fn_801623D4(s32 a, u8 *b);

s32 fn_800930D8(s32 arg0, u8 *arg1, s32 arg2) {
    u8 buf[0x38];
    u8 *q;
    u8 *r;
    s32 n;
    s32 i;

    if (arg1 == 0) {
        return -1;
    }
    n = *(s16 *)(arg1 + 4);
    r = arg1 + 1800;
    q = arg1 + 72;
    for (i = 0; i < n; i++) {
        fn_80014538(buf, q, r);
        fn_80011CCC(lbl_802CAFF0 + i * 64, buf);
        r += 48;
        q += 48;
    }
    fn_8015D214(arg2);
    fn_801623D4(arg0, lbl_802CAFF0);
    return 0;
}
