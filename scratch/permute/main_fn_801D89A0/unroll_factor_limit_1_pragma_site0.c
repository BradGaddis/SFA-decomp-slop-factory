#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_801CEB3C(...);
u32 fn_801D89A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 temp_r0;
    s32 temp_r4_2;
    s32 temp_r8;
    s32 var_r5;
    s32 var_r4;
    s32 temp_r8_2;
    void *temp_r7;
    void *temp_r4;
    u32 temp_r9;

    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    temp_r8 = M2C_FIELD(arg2, s32 *, 0) ^ 0x80000000;
    if (-((temp_r8 - temp_r8) - !M2C_CARRY) != 0) {
        return 0U;
    }
    temp_r7 = (void *) (arg0 + (arg1 * 0x74));
    temp_r9 = M2C_FIELD(temp_r7, u32 *, 0x1340);
    if (temp_r9 == 0U) {
        return 0U;
    }
    if ((s32) M2C_FIELD(temp_r7, s32 *, 0x1348) == (s32) M2C_FIELD(temp_r7, s32 *, 0x1344)) {
        var_r4 = -1;
        M2C_FIELD(arg3, M2C_UNK *, 0) = 1;
    } else {
        temp_r8_2 = (int) ((void *) (M2C_FIELD(temp_r7, s32 *, 0x134C)));
        temp_r4 = (void *) (temp_r9 + (temp_r8_2 * 0x10));
        temp_r0 = temp_r8_2 + 1;
        M2C_FIELD(temp_r4, f64 *, 0) = M2C_BITWISE(f64, M2C_FIELD(arg2, s32 *, 0));
        M2C_FIELD(temp_r4, f64 *, 8) = (f64) M2C_FIELD(arg2, f64 *, 8);
        temp_r4_2 = M2C_FIELD(temp_r7, s32 *, 0x1344);
        var_r5 = temp_r0 - temp_r4_2;
        if (temp_r0 < temp_r4_2) {
            var_r5 = temp_r0;
        }
        M2C_FIELD(temp_r7, s32 *, 0x1348) = (s32) (M2C_FIELD(temp_r7, s32 *, 0x1348) + 1);
        M2C_FIELD(temp_r7, s32 *, 0x134C) = var_r5;
        if ((s32) M2C_FIELD(temp_r7, s32 *, 0x1348) >= (s32) M2C_FIELD(temp_r7, s32 *, 0x1344)) {
            M2C_FIELD(arg3, M2C_UNK *, 0) = 1;
        } else {
            M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
        }
        var_r4 = 0;
    }
    if (var_r4 == -1) {
        return fn_801CEB3C((s32) arg0, -0xFFFBDF);
    }
    return 0U;
}
