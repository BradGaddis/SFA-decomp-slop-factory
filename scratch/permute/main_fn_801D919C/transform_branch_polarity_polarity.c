#include "types.h"


u32 fn_801D919C(u32 arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r5;
    s32 var_r5_2;
    u32 temp_r31;
    u32 var_r0;
    u32 var_r3;
    void *temp_r29;
    void *temp_r29_2;
    void *temp_r30;

    var_r3 = arg0;
    temp_r31 = var_r3;
    if ((void *) M2C_FIELD(var_r3, void **, 0x34C8) != NULL) {
        fn_801D8F1C((s32) var_r3);
        temp_r29 = M2C_FIELD(temp_r31, void **, 0x34C8);
        temp_r30 = (void *) (temp_r31 + 0x34CC);
        var_r3 = fn_801CDF30((s32) temp_r31);
        if ((s32) var_r3 == 0) {
            var_r5 = 0;
            if ((s32) M2C_FIELD(temp_r29, s32 *, 0xDAC) <= 0) {
                if ((s32) M2C_FIELD(temp_r30, s32 *, 4) == -3) {
                    var_r4 = 0;
                } else {
                    var_r4 = M2C_FIELD(temp_r29, s32 *, 0xDD4);
                }
                if (!(var_r4 >= 0)) {
        return var_r3;
    }
        var_r0 = -1U;
        var_r3 = M2C_FIELD(temp_r31 + 0x1F28 + ((M2C_FIELD((temp_r31 + (M2C_FIELD(temp_r31, s32 *, 0x1F3C) * 0x74)), s32 *, 0x1358) * 0x44) + 0x20), M2C_UNK *, 0);
        if ((s32) var_r3 >= 0) {
        var_r0 = var_r3;
        }
        if ((s32) var_r0 != -1) {
        var_r5 = 1;
        M2C_FIELD(temp_r29, s32 *, 0xDAC) = (s32) (var_r4 + var_r0);
        }
        }
        }
        if ((s32) M2C_FIELD(temp_r29, s32 *, 0xDB0) <= 0) {
        temp_r0 = M2C_FIELD(temp_r31, s32 *, 0xDE0);
        if (temp_r0 > 0) {
        M2C_FIELD(temp_r29, s32 *, 0xDB0) = temp_r0;
        var_r5 = 1;
        M2C_FIELD(temp_r29, s32 *, 0xDB4) = (s32) M2C_FIELD(temp_r31, s32 *, 0xDE4);
        }
        }
        if (var_r5 != 0) {
        temp_r29_2 = M2C_FIELD(temp_r31, void **, 0x34C8);
        temp_r0_2 = M2C_FIELD(temp_r29_2, s32 *, 0xDD0);
        if (temp_r0_2 > 0) {
        M2C_FIELD(temp_r29_2, s32 *, 0xDA8) = temp_r0_2;
        return var_r3;
        }
        var_r3 = M2C_FIELD(temp_r29_2, u32 *, 0xDC4);
        var_r5_2 = M2C_FIELD(temp_r29_2, s32 *, 0xDC8);
        var_r4_2 = M2C_FIELD(temp_r29_2, s32 *, 0xDCC);
        if ((s32) var_r3 > 0) {
        if (var_r5_2 > 0) {
        temp_r3_2 = fn_801DF5FC((s32) var_r3, var_r4_2, var_r5_2);
        M2C_FIELD(temp_r29_2, s32 *, 0xDA8) = temp_r3_2;
        return (u32) temp_r3_2;
        }
        goto block_20;
        }
        block_20:
        temp_r0_3 = M2C_FIELD(temp_r29_2, s32 *, 4);
        if (temp_r0_3 > 0) {
        M2C_FIELD(temp_r29_2, s32 *, 0xDA8) = temp_r0_3;
        return var_r3;
        }
        if ((s32) var_r3 <= 0) {
        var_r3 = M2C_FIELD(temp_r29_2, u32 *, 0xDAC);
        }
        if (var_r5_2 <= 0) {
        var_r5_2 = M2C_FIELD(temp_r29_2, s32 *, 0xDB0);
        var_r4_2 = M2C_FIELD(temp_r29_2, s32 *, 0xDB4);
        }
        if ((s32) var_r3 > 0) {
        if (var_r5_2 > 0) {
        temp_r3 = fn_801DF5FC((s32) var_r3, var_r4_2, var_r5_2);
        M2C_FIELD(temp_r29_2, s32 *, 0xDA8) = temp_r3;
        return (u32) temp_r3;
        }
        goto block_29;
        }
        block_29:
        M2C_FIELD(temp_r29_2, s32 *, 0xDA8) = (s32) M2C_FIELD(temp_r29_2, s32 *, 4);
        /* Duplicate return node #30. Try simplifying control flow for better match */
        return var_r3;
        }
        /* Duplicate return node #30. Try simplifying control flow for better match */
        return var_r3;
        }
        /* Duplicate return node #30. Try simplifying control flow for better match */
        return var_r3;
}
