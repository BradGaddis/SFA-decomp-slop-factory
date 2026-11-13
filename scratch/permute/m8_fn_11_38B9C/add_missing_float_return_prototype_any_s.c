#include "types.h"

extern s32 fn_11_3D8E0();                                  /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1520;

s16 fn_11_38B9C(u32 arg0) {
    f32 var_f0;
    s16 var_r3;
    s32 temp_cr0_eq;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    void *temp_r3;
    void *temp_r3_3;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r6;
    u8 *var_r6_2;

    temp_cr0_eq = arg0 == 0U;
    if (temp_cr0_eq == 0) {
        goto block_2;
    }
    return 1;
block_2:
    if (temp_cr0_eq != 0) {
        goto block_16;
    }
    /* add `extern f32 fn_11_3D8E0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r31 = fn_11_3D8E0();
    temp_r3 = (void *) (fn_80126D5C());
    if (temp_r3 != NULL) {
        goto block_5;
    }
    var_f0 = lbl_11_rodata_1520;
    goto block_29;
block_5:
    temp_r7 = M2C_FIELD(temp_r3, void **, 0x240);
    if (temp_r7 != NULL) {
        goto block_7;
    }
    var_f0 = lbl_11_rodata_1520;
    goto block_29;
block_7:
    var_r6 = temp_r7 + M2C_FIELD(temp_r7, s32 *, 4);
    temp_r4 = M2C_FIELD(temp_r7, s32 *, 0x14);
    var_r5 = temp_r7 + M2C_FIELD(temp_r7, s32 *, 8);
    temp_r3_2 = M2C_FIELD(temp_r7, s32 *, 0x10);
    var_ctr = temp_r4;
    if (temp_r4 <= 0) {
        goto block_11;
    }
loop_8:
    if ((s32) M2C_FIELD(var_r5, s32 *, 0) != temp_r31) {
        goto block_10;
    }
    var_f0 = M2C_FIELD(var_r5, f32 *, 0xC);
    goto block_29;
block_10:
    var_r5 += 0x6C;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_8;
    }
block_11:
    var_ctr_2 = temp_r3_2;
    if (temp_r3_2 <= 0) {
        goto block_15;
    }
loop_12:
    if ((s32) M2C_FIELD(var_r6, s32 *, 0) != temp_r31) {
        goto block_14;
    }
    var_f0 = M2C_FIELD(var_r6, f32 *, 0xC);
    goto block_29;
block_14:
    var_r6 += 0x4C;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_12;
    }
block_15:
    var_f0 = lbl_11_rodata_1520;
    goto block_29;
block_16:
    temp_r3_3 = (void *) (fn_80126D5C());
    if (temp_r3_3 != NULL) {
        goto block_18;
    }
    var_f0 = lbl_11_rodata_1520;
    goto block_29;
block_18:
    temp_r7_2 = M2C_FIELD(temp_r3_3, void **, 0x240);
    if (temp_r7_2 != NULL) {
        goto block_20;
    }
    var_f0 = lbl_11_rodata_1520;
    goto block_29;
block_20:
    var_r6_2 = temp_r7_2 + M2C_FIELD(temp_r7_2, s32 *, 4);
    temp_r4_2 = M2C_FIELD(temp_r7_2, s32 *, 0x14);
    var_r5_2 = temp_r7_2 + M2C_FIELD(temp_r7_2, s32 *, 8);
    temp_r3_4 = M2C_FIELD(temp_r7_2, s32 *, 0x10);
    var_ctr_3 = temp_r4_2;
    if (0 >= temp_r4_2) {
        goto block_24;
    }
loop_21:
    if ((s32) M2C_FIELD(var_r5_2, s32 *, 0) != 0x2A) {
        goto block_23;
    }
    var_f0 = M2C_FIELD(var_r5_2, f32 *, 0xC);
    goto block_29;
block_23:
    var_r5_2 += 0x6C;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_21;
    }
block_24:
    var_ctr_4 = temp_r3_4;
    if (temp_r3_4 <= 0) {
        goto block_28;
    }
loop_25:
    if ((s32) M2C_FIELD(var_r6_2, s32 *, 0) != 0x2A) {
        goto block_27;
    }
    var_f0 = M2C_FIELD(var_r6_2, f32 *, 0xC);
    goto block_29;
block_27:
    var_r6_2 += 0x4C;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_25;
    }
block_28:
    var_f0 = lbl_11_rodata_1520;
block_29:
    var_r3 = (s16) var_f0;
    if (var_r3 > 0) {
        goto block_31;
    }
    var_r3 = 1;
block_31:
    return var_r3;
}
