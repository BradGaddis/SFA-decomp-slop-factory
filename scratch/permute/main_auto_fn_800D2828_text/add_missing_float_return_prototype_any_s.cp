#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D6254(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern f32 lbl_802D270C;

extern "C" u32 fn_800D2828(u32 arg0, u32 arg1) {
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 *var_r6_2;
    u32 *temp_r5;
    u32 *var_r7;
    u32 var_r3;
    u8 var_r5;
    u8 var_r6;

    var_r3 = arg0;
    temp_r5 = M2C_FIELD(var_r3, u32 **, 0);
    var_r6 = 0;
    if ((temp_r5 != NULL) && ((u32) *temp_r5 == (u32) M2C_FIELD(var_r3, u32 *, 4))) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        if (arg1 != 0) {
            var_r6_2 = &sp8;
            spC = M2C_FIELD(arg1, f32 *, 4);
            sp8 = M2C_FIELD(arg1, f32 *, 0);
            sp10 = M2C_FIELD(arg1, f32 *, 8);
            sp14 = M2C_FIELD(arg1, f32 *, 0x10);
            sp18 = M2C_FIELD(arg1, f32 *, 0x14);
            sp1C = M2C_FIELD(arg1, f32 *, 0x18);
            sp20 = M2C_FIELD(arg1, f32 *, 0x20);
            sp24 = M2C_FIELD(arg1, f32 *, 0x24);
            sp28 = M2C_FIELD(arg1, f32 *, 0x28);
            sp2C = M2C_FIELD(arg1, f32 *, 0x30);
            sp30 = M2C_FIELD(arg1, f32 *, 0x34);
            sp34 = M2C_FIELD(arg1, f32 *, 0x38);
        } else {
            var_r6_2 = &lbl_802D270C;
        }
        var_r5 = 0;
        var_r7 = M2C_FIELD(var_r3, u32 **, 0);
        sp38 = M2C_FIELD(var_r6_2, f32 *, 0);
        sp3C = M2C_FIELD(var_r6_2, s32 *, 4);
        sp40 = M2C_FIELD(var_r6_2, s32 *, 8);
        sp44 = M2C_FIELD(var_r6_2, s32 *, 0xC);
        sp48 = M2C_FIELD(var_r6_2, s32 *, 0x10);
        sp4C = M2C_FIELD(var_r6_2, s32 *, 0x14);
        sp50 = M2C_FIELD(var_r6_2, s32 *, 0x18);
        sp54 = M2C_FIELD(var_r6_2, s32 *, 0x1C);
        sp58 = M2C_FIELD(var_r6_2, s32 *, 0x20);
        sp5C = M2C_FIELD(var_r6_2, s32 *, 0x24);
        sp60 = M2C_FIELD(var_r6_2, s32 *, 0x28);
        sp64 = M2C_FIELD(var_r6_2, s32 *, 0x2C);
        if ((var_r7 != NULL) && ((u32) *var_r7 == (u32) M2C_FIELD(var_r3, u32 *, 4))) {
            var_r5 = 1;
        }
        if (var_r5 != 0) {

        } else {
            var_r7 = (u32 *) 0;
        }
        /* add `extern f32 fn_800D6254(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_800D6254((u32) var_r7, (u32) &sp38);
    }
    return var_r3;
}
