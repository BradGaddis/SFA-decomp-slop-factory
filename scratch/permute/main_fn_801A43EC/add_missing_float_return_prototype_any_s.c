#include "types.h"


void fn_801A43EC(u32 arg0) {
    s32 sp8;
    s16 temp_r5;
    s16 temp_r5_2;
    s16 temp_r5_3;
    s32 *var_r29;
    s32 var_r28;
    u32 temp_r3;

    u8 *spC;
    fn_8019815C(M2C_FIELD(arg0, void **, 4));
    var_r29 = &sp8;
    var_r28 = 0;
loop_1:
    /* add `extern f32 fn_80197F5C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80197F5C((s32) M2C_FIELD(arg0, void **, 4), var_r28);
    var_r28 += 1;
    *var_r29 = (s32) (s16) temp_r3;
    var_r29 += 4;
    if ((2 > var_r28) != 0) {
        goto loop_1;
    }
    if ((s32) ((s32)0) != 1) {
        goto block_13;
    }
    temp_r5 = M2C_FIELD(arg0, s16 *, 0x42);
    if (temp_r5 != -0x80) {
        goto block_6;
    }
    if (sp8 != -0x80) {
        goto block_6;
    }
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 0, 0);
    return;
block_6:
    if (temp_r5 == -0x80) {
        goto block_9;
    }
    if (sp8 != -0x80) {
        goto block_9;
    }
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 0, (s32) temp_r5);
    return;
block_9:
    if (temp_r5 != -0x80) {
        goto block_12;
    }
    if (sp8 == -0x80) {
        goto block_12;
    }
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 0, sp8);
    return;
block_12:
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 0, sp8 + temp_r5);
    return;
block_13:
    temp_r5_2 = M2C_FIELD(arg0, s16 *, 0x42);
    if (temp_r5_2 != -0x80) {
        goto block_16;
    }
    if (sp8 != -0x80) {
        goto block_16;
    }
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 0, -0xF);
    goto block_23;
block_16:
    if (temp_r5_2 == -0x80) {
        goto block_19;
    }
    if (sp8 != -0x80) {
        goto block_19;
    }
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 0, (s32) temp_r5_2);
    goto block_23;
block_19:
    if (temp_r5_2 != -0x80) {
        goto block_22;
    }
    if (sp8 == -0x80) {
        goto block_22;
    }
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 0, sp8);
    goto block_23;
block_22:
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 0, temp_r5_2 + sp8);
block_23:
    temp_r5_3 = M2C_FIELD(arg0, s16 *, 0x44);
    if (temp_r5_3 != -0x80) {
        goto block_26;
    }
    if ((u32) spC != -0x80) {
        goto block_26;
    }
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 1, 0xF);
    return;
block_26:
    if (temp_r5_3 == -0x80) {
        goto block_29;
    }
    if ((u32) spC != -0x80) {
        goto block_29;
    }
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 1, (s32) temp_r5_3);
    return;
block_29:
    if (temp_r5_3 != -0x80) {
        goto block_32;
    }
    if ((u32) spC == -0x80) {
        goto block_32;
    }
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 1, spC);
    return;
block_32:
    fn_801A550C(M2C_FIELD(arg0, s32 *, 0xC), 1, temp_r5_3 + spC);
    return;
}
