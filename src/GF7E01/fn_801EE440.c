#include "types.h"

u8 fn_801EE3A0();
s32 fn_801EAEF4();
u8 fn_801ED3F0(u32, u32, s32 *, u32);

u32 fn_801EE440(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp8;
    u8 r;

    if ((u8) fn_801EE3A0() == 0) {
        return 1U;
    }
    if (fn_801EAEF4() == 0) {
        return 1U;
    }
    sp8 = M2C_FIELD(arg2, s32 *, 0);
    r = fn_801ED3F0(0xD0, 1, &sp8, arg1);
    M2C_FIELD(arg2, s32 *, 0) = sp8;
    switch (r) {
    case 0:
        return 0U;
    case 2:
        return 2U;
    default:
        return 1U;
    }
}
