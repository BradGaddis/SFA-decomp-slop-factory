#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_8038864C;
extern const f32 lbl_80388658;

extern u32 fn_800940CC(u32, u8 *);

u32 fn_800950A4(u8 *arg0, u32 arg1, u8 *arg2, void *arg3) {
    s32 var_r7;
    s32 temp_r3;

    var_r7 = 0;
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
    M2C_FIELD(arg0, void **, 0) = arg3;
    {
        s8 *p = (s8 *) arg2;
        for (var_r7 = 0; *p != -2; p++) {
            var_r7 = var_r7 + 1;
        }
    }
    M2C_FIELD(arg0, s16 *, 4) = var_r7;
    if (M2C_FIELD(arg0, void **, 0) == NULL) {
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
    return fn_800940CC(arg1, arg0);
}
