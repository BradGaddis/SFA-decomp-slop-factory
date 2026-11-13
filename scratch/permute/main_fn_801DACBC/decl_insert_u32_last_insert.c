#include "types.h"

typedef struct S_fn_801DACBC_0 {
    u8 pad_000[0x294];
    s32 f_294;
    u8 * f_298;
    s32 f_29C;
    s32 f_2A0;
} S_fn_801DACBC_0;

s32 fn_801DACBC(S_fn_801DACBC_0 *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r0;
    s32 var_r0_2;
    u8 *temp_r4_3;
    u32 b0;

    temp_r0 = arg0->f_294;
    if (temp_r0 == -5) {
        arg0->f_294 = arg1;
        return (s32) arg0;
    }
    temp_r5 = arg1 - temp_r0;
    if (temp_r5 != 0) {
        arg0->f_294 = arg1;
        var_r0 = temp_r5;
        temp_r4 = arg0->f_29C;
        if (temp_r4 > temp_r5) {
            var_r0 = temp_r4;
        }
        arg0->f_29C = var_r0;
        var_r0_2 = temp_r5;
        temp_r4_2 = arg0->f_2A0;
        if (temp_r4_2 < temp_r5) {
            var_r0_2 = temp_r4_2;
        }
        arg0->f_2A0 = var_r0_2;
        temp_r4_3 = arg0->f_298;
        if ((u8 *) (temp_r4_3 + 0x80010000) == (u8 *)-1U) {
            arg0->f_298 = (u8 *) temp_r5;
            return (s32) arg0;
        }
        if ((s32) temp_r4_3 <= temp_r5) {
            arg0->f_298 = (u8 *) temp_r5;
            return (s32) arg0;
        }
        temp_r0_2 = (s32) (temp_r4_3 - temp_r5) / 8;
        if (temp_r0_2 != 0) {
            arg0->f_298 = temp_r4_3 - temp_r0_2;
            return (s32) arg0;
        }
        arg0->f_298 = (u8 *) temp_r5;
        return (s32) arg0;
    }
    return (s32) arg0;
}
