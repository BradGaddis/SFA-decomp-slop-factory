#include "types.h"

u32 fn_8012F93C();                                  /* extern */

u32 OSClearStack(u32 arg0) {
    s32 *var_r5;
    s32 temp_r31;
    u32 var_ctr;
    u32 temp_r3;
    u32 temp_r0;
    u32 var_r4;
    u32 var_ctr_2;

    temp_r31 = ((((((arg0 << 0x10) & 0xFF0000 & ~0xFF000000) | (arg0 << 0x18)) & ~0xFF00) | ((arg0 << 8) & 0xFF00)) & ~0xFF) | (arg0 & 0xFF);
    /* add `extern f32 fn_8012F93C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8012F93C();
    var_r5 = (int *)(M2C_FIELD(*(void **)0x800000E4, s32 *, 0x308) + 4);
    var_r4 = (u32) ((temp_r3 + 3) - (u32) var_r5) >> 2U;
    if ((unsigned int) var_r5 < (unsigned int) temp_r3) {
        temp_r0 = var_r4 >> 3U;
        var_ctr = temp_r0;
        if (temp_r0 != 0) {
            do {
                M2C_FIELD(var_r5, s32 *, 0) = temp_r31;
                M2C_FIELD(var_r5, s32 *, 4) = temp_r31;
                M2C_FIELD(var_r5, s32 *, 8) = temp_r31;
                M2C_FIELD(var_r5, s32 *, 0xC) = temp_r31;
                M2C_FIELD(var_r5, s32 *, 0x10) = temp_r31;
                M2C_FIELD(var_r5, s32 *, 0x14) = temp_r31;
                M2C_FIELD(var_r5, s32 *, 0x18) = temp_r31;
                M2C_FIELD(var_r5, s32 *, 0x1C) = temp_r31;
                var_r5 += 0x20;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_4;
            }
        } else {
block_4:
            *((s32 *) &var_ctr_2) = var_r4;
            do {
                *var_r5 = temp_r31;
                var_r5 += 4;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    return temp_r3;
}
