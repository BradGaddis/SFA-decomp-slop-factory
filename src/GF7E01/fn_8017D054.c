#include "types.h"

extern u32 *lbl_80386AB8;
extern u32 *lbl_80386ABC;
extern u8 lbl_802FC100[];

s32 fn_8017D054(u32 a, u32 b)
{
    u32 *t;
    u8 *q;

    if (lbl_80386AB8 == NULL) {
        return -1;
    }
    if (a >= 0x100) {
        return -1;
    }
    if (lbl_80386ABC == NULL) {
        return -1;
    }
    t = (u32 *)(lbl_802FC100 + a * 8);
    if (b >= t[1]) {
        return -1;
    }
    q = (u8 *)lbl_80386AB8 + t[0] * 8;
    return *(s32 *)(q + b * 8 + 4);
}
