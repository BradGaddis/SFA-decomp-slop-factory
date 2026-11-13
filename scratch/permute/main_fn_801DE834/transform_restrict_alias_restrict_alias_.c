#include "types.h"

typedef struct S_fn_801DE834_0 {
    u32 f_000;
    u32 f_004;
    u8 pad_008[0x4];
    u32 f_00C;
} S_fn_801DE834_0;
typedef struct S_fn_801DE834_1 {
    u32 f_000;
} S_fn_801DE834_1;

s32 fn_801DE834(S_fn_801DE834_0 * __restrict arg0, S_fn_801DE834_1 * __restrict arg1) {
    S_fn_801DE834_0 *self = arg0;
    s16 temp_r5;
    u32 temp_r0;
    u32 temp_r3;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r6;

    arg1->f_000 = 0;
    var_r6 = 0;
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
        temp_r3 = self->f_00C;
        var_r0_2 = 0;
        if ((temp_r3 == 0x6B) || (temp_r3 >= 0x6E)) {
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
    temp_r5 = M2C_FIELD(self->f_004, s16 *, 0x88);
    arg1->f_000 = (s32) (s16) (u16) (((u8) ((u32) temp_r5 >> 8U) & ~0xFF00) | ((temp_r5 << 8) & 0xFF00));
    return 1;
}
