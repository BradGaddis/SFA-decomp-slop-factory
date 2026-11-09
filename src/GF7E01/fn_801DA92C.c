#include "types.h"

extern u64 __div2i(u64, u32, u32);
extern u64 lbl_8037EEE8;
extern u32 lbl_8037EEE0;

s32 fn_801DA92C(u8 *p, s32 x) {
    u32 hi;
    u32 lo;
    u64 v;
    u64 q;

    hi = *(u32 *) (p + 0x158);
    lo = *(u32 *) (p + 0x15C);
    v = ((u64) hi << 32) | (u64) lo;
    if ((s64) v < 0) {
        return -1;
    }
    q = __div2i(v * (s64) x, 0, 90000);
    lbl_8037EEE8 = v;
    lbl_8037EEE0 = (u32) q;
    return (s32) q;
}
