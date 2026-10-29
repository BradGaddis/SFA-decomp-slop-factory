#include "types.h"

__declspec(section ".data") extern u32 *lbl_80305948[65536][256];
u32 fn_8018D6BC(u16, u32);
u16 fn_8018D5DC(u32);
s32 fn_8018C08C(u32, u32, u32, u32, u32, u32, s32, f32);

s32 fn_8018A878(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    u8 *e;
    s32 v;

    if (fn_8018D6BC((u16) arg0, arg1) == 0x80000010U) {
        return -0x7FFFFFF0;
    }
    if (fn_8018D5DC(arg0) <= (u16) arg1) {
        return -0x7FFFFFEF;
    }
    e = (u8 *) lbl_80305948[(u16) arg0][(u16) arg1];
    v = *(s8 *) (e + 0x2B);
    return fn_8018C08C(arg0, arg1, arg2, arg3, arg4, 0U, v, farg0);
}
