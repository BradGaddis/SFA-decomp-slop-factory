#include "types.h"

__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_C8;
__declspec(section ".data") extern f32 lbl_17_rodata_F4;
extern f32 lbl_80385B08;

void fn_17_5FB8(void const *arg0, s32 arg3) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r6;
    s32 var_r0;
    s32 var_r0_2;
    void *temp_r3_2;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x108);
    temp_r31 = (M2C_FIELD(arg0, s32 *, 0x10C) + M2C_FIELD(arg0, s32 *, 0x110)) % 6;
    if (temp_r0 == 2) {
        goto block_18;
    }
    if (temp_r0 >= 2) {
        goto block_5;
    }
    if (temp_r0 == 0) {
        goto block_7;
    }
    if (temp_r0 >= 0) {
        goto block_9;
    }
    return;
block_5:
    if (temp_r0 >= 4) {
        goto block_29;
    }
    goto block_20;
block_7:
    if (!(M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x100) + temp_r31), u8 *, 0x21D) & 4)) {
        goto block_29;
    }
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) lbl_17_rodata_C0;
    M2C_FIELD(arg0, s32 *, 0x108) = (s32) (M2C_FIELD(arg0, s32 *, 0x108) + 1);
    return;
block_9:
    *((s32 *) &var_f1) = lbl_17_rodata_C8;
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + (lbl_80385B08 / lbl_17_rodata_F4));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x114);
    if (!(temp_f0 > var_f1)) {
        goto block_11;
    }
    goto block_12;
block_11:
    *((s32 *) &var_f1) = temp_f0;
block_12:
    M2C_FIELD(arg0, f32 *, 0x114) = var_f1;
    temp_r3 = fn_8003BF68(0x4000, 0, 4, arg3);
    var_r0 = -temp_r3;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x110) == 0) {
        goto block_14;
    }
    *((s32 *) &var_r0) = temp_r3;
block_14:
    M2C_FIELD(arg0, s32 *, 0x94) = var_r0;
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x114) != lbl_17_rodata_C8) {
        goto block_29;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x110) == 0) {
        goto block_17;
    }
    temp_r3_2 = (void *) (M2C_FIELD(arg0, s32 *, 0x100) + temp_r31);
    M2C_FIELD(temp_r3_2, u8 *, 0x21D) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0x21D) | 8);
block_17:
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) lbl_17_rodata_F4;
    M2C_FIELD(arg0, s32 *, 0x108) = (s32) (M2C_FIELD(arg0, s32 *, 0x108) + 1);
    return;
block_18:
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x118) != lbl_17_rodata_C0) {
        goto block_29;
    }
    M2C_FIELD(arg0, s32 *, 0x108) = (s32) (M2C_FIELD(arg0, s32 *, 0x108) + 1);
    return;
block_20:
    var_f1_2 = lbl_17_rodata_C0;
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) - (lbl_80385B08 / lbl_17_rodata_F4));
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x114);
    if (!(var_f1_2 > temp_f0_2)) {
        goto block_22;
    }
    goto block_23;
block_22:
    var_f1_2 = temp_f0_2;
block_23:
    M2C_FIELD(arg0, f32 *, 0x114) = var_f1_2;
    /* add `extern f32 fn_8003BF68(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_3 = fn_8003BF68(0, 0x4000, 4, arg3);
    var_r0_2 = -temp_r3_3;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x110) == 0) {
        goto block_25;
    }
    var_r0_2 = temp_r3_3;
block_25:
    M2C_FIELD(arg0, s32 *, 0x94) = var_r0_2;
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x114) != lbl_17_rodata_C0) {
        goto block_29;
    }
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x110);
    if (temp_r6 == 0) {
        goto block_28;
    }
    M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x100) + ((M2C_FIELD(arg0, s32 *, 0x10C) + temp_r6) % 6)), s8 *, 0x21D) = 0;
block_28:
    M2C_FIELD(arg0, s32 *, 0x108) = 0;
block_29:
    return;
}
