#include "types.h"

typedef struct S_fn_801DE4B8_0 {
    s32 f_000;
    u8 * f_004;
    u8 pad_008[0x4];
    s32 f_00C;
} S_fn_801DE4B8_0;
typedef struct S_fn_801DE4B8_1 {
    s32 f_000;
} S_fn_801DE4B8_1;

s32 fn_801DE4B8(S_fn_801DE4B8_0 * __restrict arg0, S_fn_801DE4B8_1 * __restrict arg1) {
    S_fn_801DE4B8_0 *self = arg0;
    s32 temp_r0;
    s32 temp_r6;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r6;
    u32 temp_r6_2;

    var_r6 = 0;
    arg1->f_000 = 0;
    temp_r0 = self->f_000;
    if (temp_r0 < 2) {
        if (temp_r0 < -1) {
            goto block_4;
        }
    } else {
block_4:
        var_r6 = 1;
    }
    if (var_r6 == 0) {
        var_r0 = 0;
    } else {
        temp_r6 = self->f_00C;
        var_r0_2 = 0;
        if ((temp_r6 == 0x6B) || (temp_r6 >= 0x6E)) {
            var_r0_2 = 1;
        }
        if (var_r0_2 == 0) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 == 0) {
        return 0;
    }
    if ((s32) self->f_00C < 0x6E) {
        return 0;
    }
    temp_r6_2 = M2C_FIELD(self->f_004, u32 *, 0xB4);
    arg1->f_000 = ((((((temp_r6_2 << 8) & 0xFF0000 & ~0xFF000000) | (temp_r6_2 << 0x18)) & ~0xFF00) | ((temp_r6_2 >> 8U) & 0xFF00)) & ~0xFF) | (temp_r6_2 >> 0x18U);
    return 1;
}
