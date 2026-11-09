#include "types.h"

extern s32 lbl_80385AF4;
s32 fn_801F6038(s32);

u16 fn_80031934(u32 arg0, u32 arg1, s32 c, s32 d) {
    u16 a = (u16) arg0;
    u16 b = (u16) arg1;
    s32 diff;
    s32 n;
    s32 q;
    s32 sign;
    diff = (u16) (b - a);
    n = d / lbl_80385AF4;
    if (diff > 0x8000) {
        diff -= 0x10000;
    }
    if (fn_801F6038(diff) <= n) {
        return b;
    }
    sign = diff < 0;
    q = diff * c / lbl_80385AF4 / 100;
    if (fn_801F6038(q) < n) {
        q = n;
        if (sign) {
            q = -n;
        }
    }
    return (u16) (a + q);
}
