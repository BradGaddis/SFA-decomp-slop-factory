#include "types.h"

extern const f32 lbl_80389C48;

u32 fn_800FB3A0(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    u16 s0;
    f32 __attribute__((aligned(16))) temp_f0;
    f32 temp_f28;
    f32 temp_f29;
    u32 temp_r26;
    u32 var_r3;
    u32 var_r29;
    u32 var_r28;
    u32 var_r3_2;

    var_r3 = arg0;
    temp_f29 = lbl_80389C48;
    M2C_FIELD(var_r3, s32 *, 0x40) = (s32) (M2C_FIELD(var_r3, s32 *, 0x40) | 0x20000);
    temp_r26 = var_r3;
    temp_f0 = M2C_FIELD(var_r3, f32 *, 0x20);
    *((s32 *) &var_r29) = arg2;
    var_r28 = arg1;
    if ((s32) arg1 != -1) {
        goto block_15;
    }
    temp_f28 = farg0 * temp_f0;
    goto loop_3;
block_2:
    M2C_FIELD(temp_r26, f32 *, 0x10) = (f32) ((temp_f29 * M2C_FIELD(temp_r26, f32 *, 0x18)) + farg1);
    M2C_FIELD(temp_r26, f32 *, 0x14) = farg2;
    /* add `extern f32 fn_8016F89C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8016F89C(temp_r26);
    var_r29 -= 1;
    M2C_FIELD(temp_r26, f32 *, 0) = (f32) (M2C_FIELD(temp_r26, f32 *, 0) - temp_f28);
loop_3:
    if ((s32) var_r29 > 0) {
        goto block_2;
    }
    return var_r3;
block_5:
    var_r3_2 = 0x66660000;
    goto loop_13;
block_6:
    M2C_FIELD(temp_r26, f32 *, 0x10) = (f32) (farg1 + ((f32) (var_r28 % 10) * M2C_FIELD(temp_r26, f32 *, 0x18)));
    M2C_FIELD(temp_r26, f32 *, 0x14) = farg2;
    if ((s32) var_r29 >= (s32) arg2) {
        goto block_11;
    }
    if (M2C_FIELD(temp_r26, f32 *, 0x10) != farg1) {
        goto block_11;
    }
    if ((var_r28 / 100) != 0) {
        goto block_10;
    }
    if ((s32) (var_r28 % 100) < 0xA) {
        goto block_12;
    }
block_10:
    fn_8016F89C(temp_r26);
    goto block_12;
block_11:
    fn_8016F89C(temp_r26);
block_12:
    var_r29 -= 1;
    M2C_FIELD(temp_r26, f32 *, 0) = (f32) (M2C_FIELD(temp_r26, f32 *, 0) - (farg0 * temp_f0));
    var_r3_2 = (u32) (var_r28 / 10) >> 0x1FU;
    var_r28 /= 0xA;
loop_13:
    if ((s32) var_r29 > 0) {
        goto block_6;
    }
    return var_r3_2;
block_15:
    goto block_5;
}
