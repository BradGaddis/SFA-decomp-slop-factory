#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8027A930;
extern void *lbl_80386AF0;

u32 fn_8015F888(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0) {
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 *temp_r28;
    f32 *temp_r29;
    f32 *temp_r29_2;
    f32 *temp_r29_3;
    f32 *temp_r30;
    f32 *temp_r31;
    f32 *temp_r6;
    f32 *temp_r6_2;
    f32 *temp_r9;
    s32 var_ctr;
    s32 var_r5;
    s32 var_r6;
    u32 temp_r4;
    u32 var_r11;
    u32 var_r12;
    u32 var_r3;
    u8 *var_r10;
    u8 var_r9;

    var_r3 = arg0;
    var_r5 = 0;
    var_r12 = arg2 * (arg4 >> 1U) * 0x10;
    var_r11 = arg3 * arg5 * 0x10;
    var_r10 = (u8 *)&lbl_8027A930 + ((arg1 - 0x21) * 0xF);
loop_1:
    temp_r4 = var_r11 >> 4U;
    var_r9 = 0x80;
    var_r6 = 0;
    goto loop_10;
block_2:
    if (!(*var_r10 & var_r9)) {
        goto block_9;
    }
    temp_r28 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
    M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r28 + 4);
    sp28 = (f32) (var_r12 >> 4U);
    *temp_r28 = sp28;
    sp20 = farg0;
    temp_r29 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
    sp24 = (f32) temp_r4;
    M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r29 + 4);
    *temp_r29 = sp24;
    temp_r29_2 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
    M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r29_2 + 4);
    *temp_r29_2 = sp20;
    var_ctr = 8 - var_r6;
    var_r3 += 1;
    if (!(var_r6 >= 8)) {
        return var_r3;
    }
        goto block_7;
        }
        loop_4:
        if (*var_r10 & var_r9) {
        goto block_6;
        }
        temp_r29_3 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        sp14 = farg0;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r29_3 + 4);
        sp1C = (f32) (var_r12 >> 4U);
        *temp_r29_3 = sp1C;
        temp_r30 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        sp18 = (f32) temp_r4;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r30 + 4);
        *temp_r30 = sp18;
        temp_r31 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r31 + 4);
        *temp_r31 = sp14;
        goto block_7;
        block_6:
        var_r12 += arg4;
        var_r9 = (var_r9 >> 1U) & 0x7F;
        var_r6 += 1;
        var_ctr -= 1;
        if (var_ctr != 0) {
        goto loop_4;
        }
        block_7:
        if (var_r6 != 8) {
        goto block_9;
        }
        temp_r9 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        sp8 = farg0;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r9 + 4);
        sp10 = (f32) (var_r12 >> 4U);
        *temp_r9 = sp10;
        temp_r6 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        spC = (f32) temp_r4;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r6 + 4);
        *temp_r6 = spC;
        temp_r6_2 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r6_2 + 4);
        *temp_r6_2 = sp8;
        goto block_11;
        block_9:
        var_r12 += arg4;
        var_r9 = (var_r9 >> 1U) & 0x7F;
        var_r6 += 1;
        loop_10:
        if (var_r6 < 8) {
        goto block_2;
        }
        block_11:
        var_r5 += 1;
        var_r12 -= arg4 * 8;
        var_r11 += arg5;
        var_r10 += 1;
        if (var_r5 < 0xF) {
        goto loop_1;
}