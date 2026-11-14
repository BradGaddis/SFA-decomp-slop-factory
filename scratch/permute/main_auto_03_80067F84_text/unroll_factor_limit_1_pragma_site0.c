#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022A04C;
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s32 lbl_80385DA8;
extern s32 lbl_80385DB4;
extern s32 lbl_80385DC0;

u32 fn_80067F84(void) {
    u8 *base;
    s32 *p7;
    s32 *p8;
    s32 *tbl;
    s16 *p;
    s32 idx;
    s16 t;
    s32 n;
    s32 v;
    s32 r;

    base = (u8 *)&lbl_802B2CD0;
    p7 = (s32 *)(base + 0x5A38);
    p8 = (s32 *)(base + 0x5B74);
    p7 = &p7[lbl_80385DA8];
    p8 = &p8[lbl_80385DA8];
    do {
        n = lbl_80385DA8;
        if (n < 1) {
            r = -1;
        } else {
            idx = *--p7;
            p8--;
            lbl_80385DA8 = n - 1;
            p = (s16 *)*(s32 *)((u8 *)&lbl_8022A04C + idx * 4);
            tbl = (s32 *)(base + 0x260);
            while ((t = *p) >= 0) {
                tbl[t] = 0;
                p++;
            }
            r = 0;
            v = *p8;
            lbl_80385DB4 = v;
            lbl_80385DC0 = v;
        }
    } while (r == 0);
    return 0U;
}

u32 fn_8006801C(void) {
    u8 *base;
    s32 v;
    s16 *p;
    s16 t;
    s32 n;
    s32 *tbl;

    base = (u8 *)&lbl_802B2CD0;
    n = lbl_80385DA8;
    if (n < 1) {
        return -1U;
    }
    lbl_80385DA8 = n - 1;
    p = (s16 *)*(s32 *)((u8 *)&lbl_8022A04C + ((s32 *)(base + 0x5A38))[n - 1] * 4);
    tbl = (s32 *)(base + 0x260);
    while ((t = *p) >= 0) {
        tbl[t] = 0;
        p++;
    }
    v = ((s32 *)(base + 0x5B74))[n - 1];
    lbl_80385DB4 = v;
    lbl_80385DC0 = v;
    return 0U;
}
