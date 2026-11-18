#include "types.h"
extern u32 fn_801239BC();

extern M2C_UNK fn_80169320(...);
u32 fn_8016625C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_r31;
    s32 __attribute__((aligned(16))) temp_r5;
    s32 temp_r5_2;
    s32 temp_r9;
    u16 temp_r0_2;
    u16 temp_r12;
    u16 var_ctr_2;
    u16 var_r3_2;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 var_ctr;
    u32 var_r31;
    u32 var_r3;
    u8 temp_r11;
    u8 *var_r30;

    /* add `extern f32 fn_80169320(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80169320((s32) arg0);
    if (var_r3 == 0) {
        return 0U;
    }
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0xC);
    if (temp_r0 != 0) {
        var_r3 = temp_r0;
    }
    temp_r0_2 = M2C_FIELD(var_r3, u16 *, 0xA);
    var_r31 = (unsigned int) ((unsigned char *) (0));
  var_r3_2 = temp_r0_2;
     var_r30 = (unsigned char *) (var_r3 + 0x20);
    if (temp_r0_2 > 0U) {
        temp_r0_3 = temp_r0_2 >> 2U;
        var_ctr = temp_r0_3;
        if (temp_r0_3 != 0) {
            do {
                temp_r5 = M2C_FIELD(var_r30, u16 *, 0x1EC) * M2C_FIELD(var_r30, u8 *, 0x1EF);
                temp_r31 = (((M2C_FIELD(var_r30, u16 *, 0x164) * M2C_FIELD(var_r30, u8 *, 0x167) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r30, u16 *, 0x16C) * M2C_FIELD(var_r30, u8 *, 0x16F) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r30, u16 *, 0xE4) * M2C_FIELD(var_r30, u8 *, 0xE7) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r30, u16 *, 0xEC) * M2C_FIELD(var_r30, u8 *, 0xEF) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r30, u16 *, 0x64) * M2C_FIELD(var_r30, u8 *, 0x67) * 4) + 0x1F) & 0xFFFFFFE0) + ((((M2C_FIELD(var_r30, u16 *, 0x6C) * M2C_FIELD(var_r30, u8 *, 0x6F) * 4) + 0x1F) & 0xFFFFFFE0) + var_r31)))));
                temp_r9 = (M2C_FIELD(var_r30, u16 *, 0x1E4) * M2C_FIELD(var_r30, u8 *, 0x1E7) * 4) + 0x1F;
                var_r30 += 0x200;
                var_r31 = (temp_r9 & 0xFFFFFFE0) + ((((temp_r5 * 4) + 0x1F) & 0xFFFFFFE0) + temp_r31);
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r3_2 &= 3;
            if (var_r3_2 != 0) {
                goto block_8;
            }
        } else {
block_8:
            var_ctr_2 = var_r3_2;
            do {
                temp_r12 = M2C_FIELD(var_r30, u16 *, 0x64);
                temp_r11 = M2C_FIELD(var_r30, u8 *, 0x67);
                temp_r5_2 = M2C_FIELD(var_r30, u16 *, 0x6C) * M2C_FIELD(var_r30, u8 *, 0x6F);
                var_r30 += 0x80;
                var_r31 = (((temp_r12 * temp_r11 * 4) + 0x1F) & 0xFFFFFFE0) + ((((4 * temp_r5_2) + 0x1F) & 0xFFFFFFE0) + var_r31);
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    return var_r31;
}
