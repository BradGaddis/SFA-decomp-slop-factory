#include "types.h"
extern u8 lbl_80305948[];
extern s32 fn_8018D670(u16 id);
extern u16 fn_8018D5DC(u16 id);
extern s32 fn_8018C08C(u16, u16, s32, s32, s32, s32, s32, f32);

s32 fn_8018A7C0(s32 id, u16 idx, s32 a2, s32 a3, s32 a4, f32 f) {
    s32 r = fn_8018D670((u16)id);
    u8 *base;
    u8 *p;
    if (r < 0) {
        return r;
    }
    if (fn_8018D5DC((u16)r) <= (u16)idx) {
        return 0x80000011;
    }
    base = lbl_80305948 + (r << 10);
    p = *(u8 **)(base + (((u16)idx) << 2));
    return fn_8018C08C((u16)r, idx, a2, a3, a4, 0, *(s8 *)(p + 0x2b), f);
}
