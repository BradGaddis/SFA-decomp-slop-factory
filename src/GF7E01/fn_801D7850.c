#include "types.h"

u32 fn_801D7850(u32 arg0) {
    s32 spC;
    s32 sp8;
    s32 temp_r30_2;
    s32 temp_r30_3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    u32 temp_r31;
    u32 var_r30;
    void **temp_r3;
    void *temp_r30;
    void *temp_r5;

    if (fn_801D946C(arg0, 0x43U) == 0) {
        return 0U;
    }
    if (fn_801D946C(arg0, 0xFU) == 0) {
        return 0U;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x50) != 0) {
        return 0U;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) != 4) {
        return 0U;
    }
    if ((fn_801D946C(arg0, 5U) != 0) && (fn_801DB158(arg0, 6U) != 0)) {
        var_r0 = 1;
    } else if ((fn_801D946C(arg0, 6U) != 0) && (fn_801DB158(arg0, 7U) != 0)) {
        var_r0 = 1;
    } else {
        var_r30 = 0;
loop_15:
        if (fn_801CC9E8(arg0, var_r30) != 0) {
            var_r0 = 1;
        } else {
            var_r30 += 1;
            if ((s32) var_r30 >= 8) {
                var_r0 = 0;
            } else {
                goto loop_15;
            }
        }
    }
    if (var_r0 != 0) {
        return 0U;
    }
    if ((fn_801D946C(arg0, 5U) == 1) && ((s32) M2C_FIELD(arg0, s32 *, 0x974) == 0)) {
        return 0U;
    }
    if ((fn_801D946C(arg0, 6U) == 1) && (fn_801CC8D0(arg0, 2U) > 0)) {
        return 0U;
    }
    if ((fn_801DB13C(arg0, 1U) != 0) && (fn_801CC8D0(arg0, 0U) > 0)) {
        return 0U;
    }
    if (fn_801D946C(arg0, 5U) == 1) {
        temp_r30 = (void *)((u8 *) arg0 + M2C_FIELD(arg0, s32 *, 0x1FC0) * 0x74 + 0x1318);
        temp_r3 = M2C_FIELD(temp_r30, void ***, 4);
        temp_r5 = *temp_r3;
        temp_r3_2 = M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r3, 1, temp_r5);
        if ((temp_r3_2 >= (s32) ((M2C_FIELD(temp_r30, s32 *, 0xC) * 0x50) / 100)) || (temp_r3_2 >= fn_801D946C(arg0, 0x46U))) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 != 0) {
            return 0U;
        }
        goto block_37;
    }
block_37:
    fn_801DA724((void *) arg0, &spC, &sp8);
    temp_r30_2 = M2C_FIELD(arg0, s32 *, 0xFAC);
    temp_r31 = M2C_FIELD(arg0, u32 *, 0xFB0);
    temp_r30_2 -= fn_801DF5FC(fn_801D946C(arg0, 0x44U), temp_r31, 0xF4240U);
    if ((spC <= 0) || (temp_r30_2 <= 0)) {
        return 0U;
    }
    return fn_801DA3D0(spC, sp8, temp_r30_2, (s32) temp_r31) == 0;
}
