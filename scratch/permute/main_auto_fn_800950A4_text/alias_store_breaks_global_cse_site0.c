#include "types.h"

extern f32 lbl_8038864C;
extern const f32 lbl_80388658;

u32 fn_800950A4(u32 arg0, u32 arg1, u32 arg2) {
    s16 temp_r3;
    u32 var_r3;
    s16 var_r7;

    var_r7 = 0;
    M2C_FIELD(arg0, s16 *, 6) = 0;
    M2C_FIELD(arg0, s16 *, 8) = 0;
    *((s32 *) &var_r3) = arg2;
    M2C_FIELD(arg0, s16 *, 0xA) = 0;
    M2C_FIELD(arg0, s16 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80388658;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_8038864C;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80388658;
    M2C_FIELD(arg0, s8 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 0x21) = 0;
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    M2C_FIELD(arg0, s8 *, 0x23) = 0;
    M2C_FIELD(arg0, s16 **, 0) = (s16 *) ((s32)0);
    goto loop_2;
block_1:
    var_r7 += 1;
    var_r3 += 1;
loop_2:
    if ((s8) M2C_FIELD(var_r3, M2C_UNK *, 0) != -2) {
        goto block_1;
    }
    M2C_FIELD(arg0, s16 *, 4) = var_r7;
    if ((s16 *) M2C_FIELD(arg0, s16 **, 0) == NULL) {
        goto block_7;
    }
    M2C_FIELD(arg0, s16 *, 6) = 0;
    M2C_FIELD(arg0, s16 *, 8) = 0;
    M2C_FIELD(arg0, s16 *, 0xA) = 0;
    M2C_FIELD(arg0, s16 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80388658;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_8038864C;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_80388658;
    M2C_FIELD(arg0, s8 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 0x21) = 0;
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    M2C_FIELD(arg0, s8 *, 0x23) = 0;
    temp_r3 = *M2C_FIELD(arg0, s16 **, 0);
    if (temp_r3 < 0) {
        goto block_7;
    }
    if (temp_r3 >= 0x610) {
        goto block_7;
    }
    M2C_FIELD(arg0, s8 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 0x21) = 1;
    M2C_FIELD(arg0, s16 *, 6) = 0;
    M2C_FIELD(arg0, s16 *, 8) = 0;
    M2C_FIELD(arg0, s16 *, 0xA) = temp_r3;
    M2C_FIELD(arg0, s16 *, 0xC) = temp_r3;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) lbl_80388658;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_80388658;
block_7:
    return fn_800940CC(arg1, arg0, arg2, lbl_80388658, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
}
