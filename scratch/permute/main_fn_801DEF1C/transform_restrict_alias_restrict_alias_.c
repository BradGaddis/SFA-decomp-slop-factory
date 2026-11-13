#include "types.h"

typedef struct S_fn_801DEF1C_0 {
    s32 f_000;
    u8 * f_004;
    u8 pad_008[0x4];
    s32 f_00C;
} S_fn_801DEF1C_0;
typedef struct S_fn_801DEF1C_2 {
    s32 f_000;
} S_fn_801DEF1C_2;
typedef struct S_fn_801DEF1C_4 {
    u8 pad_000[0x198];
    u8 f_198;
    u8 pad_199[0x3F];
    u8 f_1D8;
} S_fn_801DEF1C_4;

s32 fn_801DEF1C(S_fn_801DEF1C_0 * __restrict arg0, s32 arg1, S_fn_801DEF1C_2 * __restrict arg2, s32 arg3, S_fn_801DEF1C_4 * __restrict arg4, s32 arg5) {
    S_fn_801DEF1C_0 *self = arg0;
    s32 temp_r0;
    s32 temp_r3;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r6;
    u8 *var_r7;
    u8 *var_r3;

    var_r6 = 0;
    arg2->f_000 = 0;
    temp_r0 = self->f_000;
    var_r7 = self->f_004;
    if (temp_r0 < 2) {
        if ((temp_r0 < -1) != 0) {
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
    var_r3 = NULL;
    var_ctr = 0xD;
loop_16:
    if ((u8) M2C_FIELD(var_r7, u8 *, 0x198) == (u8) arg1) {
        var_r3 = var_r7 + 0x180;
    } else if ((u8) M2C_FIELD(var_r7, u8 *, 0x1D8) == (u8) arg1) {
        var_r3 = var_r7 + 0x1C0;
    } else {
        var_r7 += 0x80;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_16;
        }
    }
    if (var_r3 != NULL) {
        arg2->f_000 = 1;
    } else {
        arg2->f_000 = 0;
    }
    return 1;
}
