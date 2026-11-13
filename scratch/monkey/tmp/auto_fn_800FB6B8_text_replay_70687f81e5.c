#include "types.h"

extern const f32 lbl_80389BE4;
extern f32 lbl_80389C48;

u32 fn_800FB6B8(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 temp_f0;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    u32 temp_r31;
    u32 var_r27;
    u32 var_r28;
    u32 var_r3;
    u32 var_r3_2;

    var_r3 = arg0;
    temp_f0 = M2C_FIELD(var_r3, f32 *, 0x20);
    temp_r31 = var_r3;
    var_r27 = arg1;
    var_r28 = arg2;
    if ((s32) arg1 != -1) {
        goto block_9;
    }
    temp_f29 = farg0 * temp_f0;
    temp_f31 = lbl_80389C48;
    temp_f30 = lbl_80389BE4;
    goto loop_3;
block_2:
    M2C_FIELD(temp_r31, f32 *, 0x10) = (f32) ((temp_f31 * M2C_FIELD(temp_r31, f32 *, 0x18)) + temp_f30);
    M2C_FIELD(temp_r31, f32 *, 0x14) = temp_f30;
    var_r3 = fn_8016F89C(temp_r31);
    var_r28 -= 1;
    M2C_FIELD(temp_r31, f32 *, 0) = (f32) (M2C_FIELD(temp_r31, f32 *, 0) - temp_f29);
loop_3:
    if ((s32) var_r28 > 0) {
        goto block_2;
    }
    return var_r3;
block_5:
    var_r3_2 = 0x66660000;
    temp_f30_2 = lbl_80389BE4;
    goto loop_7;
block_6:
    M2C_FIELD(temp_r31, f32 *, 0x10) = (f32) (temp_f30_2 + ((f32) (var_r27 % 10) * M2C_FIELD(temp_r31, f32 *, 0x18)));
    M2C_FIELD(temp_r31, f32 *, 0x14) = temp_f30_2;
    fn_8016F89C(temp_r31);
    var_r28 -= 1;
    M2C_FIELD(temp_r31, f32 *, 0) = (f32) (M2C_FIELD(temp_r31, f32 *, 0) - (farg0 * temp_f0));
    var_r3_2 = (u32) (var_r27 / 10) >> 0x1FU;
    var_r27 /= 0xA;
loop_7:
    if ((s32) var_r28 > 0) {
        goto block_6;
    }
    return var_r3_2;
block_9:
    goto block_5;
}