#include "types.h"

u32 fn_801D8F1C(u32 arg0) {
    void *temp_r31;
    void *temp_r30_2;
    u32 var_r4_2;
    u32 var_r3_2;
    u32 var_r3;
    u32 temp_r30;
    s32 var_r5;
    s32 var_r4;
    s32 var_r29;
    s32 var_r28;
    s32 var_r0_2;
    s32 var_r0;
    s32 temp_r5;
    s32 temp_r3_4;
    s32 temp_r3_3;
    s32 temp_r3_2;
    s32 temp_r3;
    s32 temp_r0_2;
    s32 temp_r0;

    var_r3 = arg0;
    temp_r30 = var_r3;
    temp_r31 = M2C_FIELD(var_r3, void **, 0x34C8);
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0) == 0) {
        var_r3 = fn_801DB13C((s32) var_r3, 3);
        if (((s32) var_r3 != 0) && (var_r3 = fn_801D946C((void *) temp_r30, 6), (((s32) var_r3 == 1) != 0))) {
            var_r29 = 1;
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0xD0C) == 0) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
        } else {
            var_r29 = 0;
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            var_r3 = fn_801DB13C((s32) temp_r30, 2);
            if (((s32) var_r3 != 0) && (var_r3 = fn_801D946C((void *) temp_r30, 5), (((s32) var_r3 == 1) != 0))) {
                var_r28 = 1;
                if ((s32) M2C_FIELD(temp_r31, s32 *, 0xAD0) == 0) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 0;
                }
            } else {
                var_r28 = 0;
                var_r0_2 = 0;
            }
            if (var_r0_2 == 0) {
                var_r3 = fn_801DB13C((s32) temp_r30, 1);
                if (((u32) (-(s32) var_r3 | var_r3) >> 0x1FU) != 0) {
                    M2C_FIELD(temp_r31, s32 *, 0x8A0) = 1;
                    temp_r3_3 = M2C_FIELD(temp_r31, s32 *, 0xC);
                    if ((temp_r3_3 != 0) && ((s32) M2C_FIELD(temp_r31, s32 *, 0x18) > 0)) {
                        temp_r3_4 = M2C_FIELD(temp_r31, s32 *, 0xDC4);
                        temp_r5 = M2C_FIELD(temp_r31, s32 *, 0x40);
                        if ((temp_r3_4 > 0) && (temp_r5 > 0)) {
                            var_r3_2 = fn_801DF5FC((u32) temp_r3_4, 0x3E8U, (u32) temp_r5);
                        } else {
                            var_r3_2 = (u32) M2C_FIELD(temp_r31, s32 *, 0x18);
                        }
                    } else if ((temp_r3_3 != 0) && (fn_801CDFF0((void *) temp_r30) < 0x6C)) {
                        var_r3_2 = (s32) ((s32) M2C_FIELD(temp_r31, s32 *, 0x8A4) << 0xB) / 2018;
                    } else {
                        var_r3_2 = M2C_FIELD(temp_r31, u32 *, 0x8A4);
                    }
                    var_r4 = M2C_FIELD(temp_r31, s32 *, 0x8A8);
                    goto block_32;
                }
                if (var_r28 != 0) {
                    var_r3_2 = M2C_FIELD(temp_r31, u32 *, 0xAD4);
                    var_r4 = M2C_FIELD(temp_r31, s32 *, 0xAD8);
                    goto block_32;
                }
                if (var_r29 != 0) {
                    var_r3_2 = M2C_FIELD(temp_r31, u32 *, 0xD10);
                    var_r4 = M2C_FIELD(temp_r31, s32 *, 0xD14);
                    goto block_32;
                }
                return var_r3;
block_32:
                {
                    M2C_FIELD(temp_r31, u32 *, 4) = var_r3_2;
                    M2C_FIELD(temp_r31, s32 *, 8) = var_r4;
                    M2C_FIELD(temp_r31, s32 *, 0) = 1;
                    temp_r30_2 = M2C_FIELD(temp_r30, void **, 0x34C8);
                    temp_r0 = M2C_FIELD(temp_r30_2, s32 *, 0xDD0);
                    if (temp_r0 > 0) {
                        M2C_FIELD(temp_r30_2, s32 *, 0xDA8) = temp_r0;
                        return var_r3_2;
                    }
                    var_r3 = M2C_FIELD(temp_r30_2, u32 *, 0xDC4);
                    var_r5 = M2C_FIELD(temp_r30_2, s32 *, 0xDC8);
                    var_r4_2 = M2C_FIELD(temp_r30_2, u32 *, 0xDCC);
                    if (((s32) var_r3 > 0) && (var_r5 > 0)) {
                        temp_r3_2 = fn_801DF5FC(var_r3, var_r4_2, (u32) var_r5);
                        M2C_FIELD(temp_r30_2, s32 *, 0xDA8) = temp_r3_2;
                        return (u32) temp_r3_2;
                    }
                    temp_r0_2 = M2C_FIELD(temp_r30_2, s32 *, 4);
                    if (temp_r0_2 > 0) {
                        M2C_FIELD(temp_r30_2, s32 *, 0xDA8) = temp_r0_2;
                        return var_r3;
                    }
                    if ((s32) var_r3 <= 0) {
                        var_r3 = M2C_FIELD(temp_r30_2, u32 *, 0xDAC);
                    }
                    if (var_r5 <= 0) {
                        var_r5 = M2C_FIELD(temp_r30_2, s32 *, 0xDB0);
                        var_r4_2 = M2C_FIELD(temp_r30_2, u32 *, 0xDB4);
                    }
                    if (((s32) var_r3 > 0) && (var_r5 > 0)) {
                        temp_r3 = fn_801DF5FC(var_r3, var_r4_2, (u32) var_r5);
                        M2C_FIELD(temp_r30_2, s32 *, 0xDA8) = temp_r3;
                        return (u32) temp_r3;
                    }
                    M2C_FIELD(temp_r30_2, s32 *, 0xDA8) = (s32) M2C_FIELD(temp_r30_2, s32 *, 4);
                    return var_r3;
                }
                return var_r3;
            }
            return var_r3;
        }
        return var_r3;
    }
    return var_r3;
}
