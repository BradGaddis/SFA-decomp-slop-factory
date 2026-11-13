#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s8 lbl_80386148;
extern u8 lbl_8029C640[];
extern s32 fn_800C5468(void);

s32 fn_8001A128(void) {
    s32 total;
    u8 *p;
    s32 i;
    s32 j;
    s16 st;

    if (lbl_80386148 != 0) {
        return fn_800C5468();
    }
    total = 0;
    p = lbl_8029C640;
    for (i = 0; i < 0x48; i += 3) {
        for (j = 0; j < 4; j++) {
            st = M2C_FIELD(p, s16 *, 0x38);
            if (st == 2) {
                total += M2C_FIELD(p, s32 *, 0x14) - M2C_FIELD(p, s32 *, 0x18);
            } else if (st == 1) {
                total += M2C_FIELD(p, s32 *, 0x14);
            }
            p += 0x44;
        }
    }
    return total;
}
