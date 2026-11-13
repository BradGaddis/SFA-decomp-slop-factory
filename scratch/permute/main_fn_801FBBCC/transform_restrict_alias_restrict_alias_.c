#include "types.h"
extern u32 __StringRead;

extern s32 lbl_80386BE0;

u32 fn_801FBBCC(u32 arg0, u32 * __restrict arg1, u32 arg2) {
    u32 *self = arg1;
    s32 sp18;
    u32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u32 var_r3;

    sp18 = 0;
    sp14 = arg0;
    var_r3 = fn_801FC0C8(arg2, 0x7FFFFFFFU, (u32) __StringRead, (u32) &sp14, (u32) &sp10, (u32) &spC, (u32) &sp8);
    if (self != 0) {
        *self = (s32) (arg0 + sp10);
    }
    if ((sp8 != 0) || ((spC == 0) && (var_r3 > 0x7FFFFFFFU)) || ((spC != 0) && (var_r3 > 0x80000000U))) {
        lbl_80386BE0 = 0x22;
        return (spC != 0) + 0x7FFFFFFF;
    }
    if (spC != 0) {
        var_r3 = (u32) -(s32) var_r3;
    }
    return var_r3;
}
