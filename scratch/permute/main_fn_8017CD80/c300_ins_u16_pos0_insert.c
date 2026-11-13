#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FC100;
extern u32 lbl_80386AB8;
extern u32 lbl_80386ABC;

u32 fn_8017CD80(u32 arg0, u32 arg1) {
    u16 s0;
    s32 *var_r31;
    s32 temp_cr0_eq;
    s32 temp_r0;
    s32 var_r5;
    u32 temp_r0_2;
    u32 temp_r30;
    u32 temp_r30_2;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r3;
    u32 var_r8;
    u8 *temp_r31;

    var_r3 = arg0;
    temp_r30 = var_r3;
    if ((u32) lbl_80386AB8 == 0U) {
        goto block_14;
    }
    if (temp_r30 >= 0x100U) {
        goto block_14;
    }
    if ((u32) lbl_80386ABC == 0U) {
        goto block_14;
    }
    var_r3 = (u32) &lbl_802FC100;
    temp_r31 = (unsigned char *) ((u32) (u8 *)&lbl_802FC100 + (temp_r30 * 8));
    var_r8 = M2C_FIELD(temp_r31, u32 *, 4);
    temp_cr0_eq = var_r8 == 0U;
    if (temp_cr0_eq != 0) {
        goto block_14;
    }
    var_r5 = M2C_FIELD(temp_r31, s32 *, 0);
    var_r3 = lbl_80386AB8 + (var_r5 * 8);
    var_ctr = var_r8;
    if (temp_cr0_eq != 0) {
        goto block_7;
    }
loop_5:
    if ((u32) M2C_FIELD(var_r3, u32 *, 4) == arg1) {
        goto block_7;
    }
    var_r3 += 8;
    var_r5 += 1;
    var_r8 -= 1;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_5;
    }
block_7:
    if (var_r8 == 0U) {
        goto block_14;
    }
    temp_r0 = var_r5 + 1;
    fn_8016018C(lbl_80386AB8 + (var_r5 * 8), lbl_80386AB8 + (temp_r0 * 8), (lbl_80386ABC - temp_r0) * 8);
    temp_r30_2 = 0xFF - temp_r30;
    var_r3 = temp_r30_2;
    M2C_FIELD(temp_r31, u32 *, 4) = (u32) (M2C_FIELD(temp_r31, u32 *, 4) - 1);
    var_r31 = (int *) (temp_r31 + 8);
    lbl_80386ABC -= 1;
    if (temp_r30_2 == 0) {
        goto block_14;
    }
    temp_r0_2 = temp_r30_2 >> 3U;
    var_ctr_2 = temp_r0_2;
    if (temp_r0_2 == 0) {
        goto block_12;
    }
loop_10:
    M2C_FIELD(var_r31, s32 *, 0) -= 1;
    M2C_FIELD(var_r31, s32 *, 8) = (s32) (M2C_FIELD(var_r31, s32 *, 8) - 1);
    M2C_FIELD(var_r31, s32 *, 0x10) = (s32) (M2C_FIELD(var_r31, s32 *, 0x10) - 1);
    M2C_FIELD(var_r31, s32 *, 0x18) = (s32) (M2C_FIELD(var_r31, s32 *, 0x18) - 1);
    M2C_FIELD(var_r31, s32 *, 0x20) = (s32) (M2C_FIELD(var_r31, s32 *, 0x20) - 1);
    M2C_FIELD(var_r31, s32 *, 0x28) = (s32) (M2C_FIELD(var_r31, s32 *, 0x28) - 1);
    M2C_FIELD(var_r31, s32 *, 0x30) = (s32) (M2C_FIELD(var_r31, s32 *, 0x30) - 1);
    M2C_FIELD(var_r31, s32 *, 0x38) = (s32) (M2C_FIELD(var_r31, s32 *, 0x38) - 1);
    var_r31 += 0x40;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_10;
    }
    var_r3 &= 7;
    if (var_r3 == 0) {
        goto block_14;
    }
block_12:
    var_ctr_3 = var_r3;
loop_13:
    *var_r31 -= 1;
    var_r31 += 8;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_13;
    }
block_14:
    return var_r3;
}
