#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_802C07B0[];
extern u8 lbl_8022CD48[];
extern u32 lbl_80385F2C;
extern f32 lbl_80385AF8;
extern f32 lbl_80388604;

s32 fn_80090EBC(s32 arg0, f32 arg1)
{
    s32 i;
    s32 v;
    u8 *p;
    u8 *q;

    p = lbl_802C07B0;
    for (i = 0; i != 0x80; i++) {
        if (arg0 == *(s32 *)(p + 0x68)) goto found;
        p += 0x74;
    }
    i = -1;
found:
    if (lbl_80385F2C == 0 || i < 0 || i >= 0x80) {
        return -1;
    }
    p = lbl_802C07B0 + i * 0x74;
    v = *(s16 *)(p + 0x30);
    q = lbl_8022CD48 + v * 0x18;
    *(s16 *)(p + 0x32) = (s16)(s32)(*(f32 *)(q + 0x14) +
        (lbl_80385AF8 * (*(f32 *)(q + 0x10) * arg1)) / lbl_80388604);
    return i;
}
