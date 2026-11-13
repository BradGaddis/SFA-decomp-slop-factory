#include "types.h"

extern f32 fn_11_38D38();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_bss_90;
__declspec(section ".data") extern u8 lbl_11_bss_A0;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_1598;
__declspec(section ".data") extern s32 lbl_11_rodata_15A0;
__declspec(section ".data") extern f32 lbl_11_rodata_15F4;
__declspec(section ".data") extern f32 lbl_11_rodata_1608;

    extern M2C_UNK fn_800CA318;
void fn_11_3B2EC(u8 * __restrict arg0, s32 arg1, void * __restrict arg2, s32 * __restrict arg3) {
    u8 *self = arg0;
    s32 sp60;
    s32 sp5C;
    M2C_UNK sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f30;
    f32 temp_f31;
    s16 temp_r0_2;
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r5;
    u32 temp_r8;
    void *temp_r24;
    u32 var_r23;

    u8 *sp40;
    temp_r0 = *arg3;
    temp_f31 = (f32) M2C_FIELD(self, s16 *, 0xDE) / (f32) M2C_FIELD(self, s16 *, 0xE0);
    temp_f30 = lbl_11_rodata_15F4 - temp_f31;
    if (temp_r0 == 1) {
        goto block_17;
    }
    if (temp_r0 >= 1) {
        goto block_4;
    }
    if (temp_r0 >= 0) {
        goto block_6;
    }
    return;
block_4:
    if (temp_r0 >= 3) {
        goto block_26;
    }
    goto block_22;
block_6:
    temp_r0_2 = M2C_FIELD(self, s16 *, 0xF4);
    if (temp_r0_2 == 0x32) {
        goto block_8;
    }
    if (temp_r0_2 != 0x3C) {
        goto block_16;
    }
block_8:
    if ((s8) lbl_11_bss_A0 != 0) {
        goto block_10;
    }
    fn_801EF254((u32) &lbl_11_bss_90, (u32) fn_800CA318, 0U, 8U, 2U);
    lbl_11_bss_A0 = 1;
block_10:
    temp_r8 = CLZ(0x3C - M2C_FIELD(self, s16 *, 0xF4));
    sp5C = M2C_FIELD(&lbl_11_rodata_1598, s32 *, 0);
    sp60 = M2C_FIELD(&lbl_11_rodata_1598, s32 *, 4);
    temp_r31 = (temp_r8 >> 3U) & 0x1FFFFFFC;
    temp_r24 = (u8 *)&lbl_11_bss_90 + ((temp_r8 >> 2U) & 0x3FFFFFF8);
    var_r23 = 1U;
    goto loop_14;
block_11:
    fn_800D335C((u32) &sp54, (u32) temp_r24, 0U, 0xD6U, 0U, 0U, 0U, 1U, (f32) *(&temp_r31 + sp5C));
  sp4C = temp_r5;
     temp_r5 = M2C_FIELD(temp_r24, s32 *, 0);
    sp50 = M2C_FIELD(temp_r24, s32 *, 4);
    if (fn_800D1468(&sp4C, 0x2800, temp_r5, ((s32)0)) != 0) {
        goto block_13;
    }
    fn_800C9B60(temp_r24);
block_13:
    var_r23 = 0U;
loop_14:
    sp8 = lbl_11_rodata_15A0;
    sp44 = M2C_FIELD(temp_r24, s32 *, 0);
    sp48 = M2C_FIELD(temp_r24, s32 *, 4);
    if (fn_800D13CC(&sp44, 0, 0, (s32) (self + 0x40), &sp8) != -1) {
        goto block_16;
    }
    if (var_r23 != 0U) {
        goto block_11;
    }
block_16:
    *arg3 += 1;
    return;
block_17:
    if (!(temp_f31 < (lbl_11_rodata_1608 * fn_11_38D38(arg1, 6)))) {
        goto block_26;
    }
    fn_800D335C((u32) &sp3C, 0U, (u32) self, 0x39U, 0U, 0U, 0U, 1U, temp_f30);
    M2C_FIELD(arg2, s32 *, 0) = sp3C;
    M2C_FIELD(arg2, s32 *, 4) = (int) (sp40);
    sp34 = M2C_FIELD(arg2, s32 *, 0);
    sp38 = M2C_FIELD(arg2, s32 *, 4);
    fn_800D2EF8(&sp34, (s32) (self + 0x40));
    if ((s16) M2C_FIELD(self, s16 *, 0xF4) != 0x3C) {
        goto block_20;
    }
    sp2C = M2C_FIELD(arg2, s32 *, 0);
    sp30 = M2C_FIELD(arg2, s32 *, 4);
    fn_800D27A8(&sp2C);
    goto block_21;
block_20:
    sp24 = M2C_FIELD(arg2, s32 *, 0);
    sp28 = M2C_FIELD(arg2, s32 *, 4);
    fn_800D27A8(&sp24);
block_21:
    *arg3 += 1;
    return;
block_22:
    if ((s16) M2C_FIELD(self, s16 *, 0xF4) != 0x3C) {
        goto block_24;
    }
    sp1C = M2C_FIELD(arg2, s32 *, 0);
    sp20 = M2C_FIELD(arg2, s32 *, 4);
    fn_800D27A8(&sp1C);
    goto block_25;
block_24:
    sp14 = M2C_FIELD(arg2, s32 *, 0);
    sp18 = M2C_FIELD(arg2, s32 *, 4);
    fn_800D27A8(&sp14);
block_25:
    spC = M2C_FIELD(arg2, s32 *, 0);
    sp10 = M2C_FIELD(arg2, s32 *, 4);
    fn_800D235C(&spC);
block_26:
    return;
}
