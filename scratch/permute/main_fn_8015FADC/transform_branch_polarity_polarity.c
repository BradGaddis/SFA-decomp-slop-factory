#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8027B96C;
__declspec(section ".data") extern M2C_UNK lbl_8027F6D4;
extern void *lbl_80386AF0;

u32 fn_8015FADC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 sp8;
    f32 spC;
    f32 *temp_r11;
    f32 *temp_r11_2;
    f32 *temp_r11_3;
    f32 *temp_r12;
    f32 *temp_r12_2;
    f32 *temp_r12_3;
    f32 *temp_r5_2;
    f32 *temp_r5_3;
    f32 *temp_r7;
    s32 var_ctr;
    s32 var_r6;
    s32 var_r7;
    u16 temp_r0;
    u16 var_r9;
    u32 temp_r5;
    u32 var_r27;
    u32 var_r28;
    u32 var_r29;
    void *var_r0;
    u8 *var_r8;

    var_r27 = arg0;
    var_r28 = arg2 * (arg4 >> 1U) * 0x10;
    var_r29 = arg3 * arg5 * 0x10;
    if (!(arg1 >= -0x7761U)) {
        return var_r27;
    }
        goto block_2;
        }
        var_r0 = (u8 *)&lbl_8027B96C + (fn_8015FD9C((s32) arg1) * 0x1E);
        goto block_3;
        block_2:
        var_r0 = (u8 *)&lbl_8027F6D4 + (fn_8015FE9C((s32) arg1, (s32) arg1, (s32) arg2) * 0x1E);
        block_3:
        var_r8 = var_r0;
        var_r6 = 0;
        loop_4:
        var_r9 = 0x8000;
        temp_r5 = var_r29 >> 4U;
        temp_r0 = (M2C_FIELD(var_r8, u8 *, 1) & ~0xFF00) | ((M2C_FIELD(var_r8, u8 *, 0) << 8) & 0xFF00);
        var_r7 = 0;
        goto loop_13;
        block_5:
        if (!(temp_r0 & var_r9)) {
        goto block_12;
        }
        var_r27 += 1;
        temp_r12 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        sp20 = farg0;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r12 + 4);
        sp28 = (f32) (var_r28 >> 4U);
        *temp_r12 = sp28;
        temp_r12_2 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        sp24 = (f32) temp_r5;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r12_2 + 4);
        *temp_r12_2 = sp24;
        temp_r12_3 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r12_3 + 4);
        *temp_r12_3 = sp20;
        var_ctr = 0xF - var_r7;
        if (var_r7 >= 0xF) {
        goto block_10;
        }
        loop_7:
        if (temp_r0 & var_r9) {
        goto block_9;
        }
        temp_r11 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        sp14 = farg0;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r11 + 4);
        sp1C = (f32) (var_r28 >> 4U);
        *temp_r11 = sp1C;
        temp_r11_2 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        sp18 = (f32) temp_r5;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r11_2 + 4);
        *temp_r11_2 = sp18;
        temp_r11_3 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r11_3 + 4);
        *temp_r11_3 = sp14;
        goto block_10;
        block_9:
        var_r28 += arg4;
        var_r9 = (var_r9 >> 1U) & 0x7FFF;
        var_r7 += 1;
        var_ctr -= 1;
        if (var_ctr != 0) {
        goto loop_7;
        }
        block_10:
        if (var_r7 != 0xF) {
        goto block_12;
        }
        temp_r7 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        sp8 = farg0;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r7 + 4);
        sp10 = (f32) (var_r28 >> 4U);
        *temp_r7 = sp10;
        temp_r5_2 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        spC = (f32) temp_r5;
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r5_2 + 4);
        *temp_r5_2 = spC;
        temp_r5_3 = M2C_FIELD(lbl_80386AF0, f32 **, 8);
        M2C_FIELD(lbl_80386AF0, f32 **, 8) = (f32 *) (temp_r5_3 + 4);
        *temp_r5_3 = sp8;
        goto block_14;
        block_12:
        var_r28 += arg4;
        var_r9 = (var_r9 >> 1U) & 0x7FFF;
        var_r7 += 1;
        loop_13:
        if (var_r7 < 0xF) {
        goto block_5;
        }
        block_14:
        var_r6 += 1;
        var_r28 -= arg4 * 0xF;
        var_r29 += arg5;
        var_r8 += 2;
        if (var_r6 < 0xF) {
        goto loop_4;
}
