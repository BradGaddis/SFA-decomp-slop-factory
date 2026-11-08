#include "types.h"

s32 fn_801DF7C8();

u32 fn_801D8054(u32 arg0) {
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r27;
    s32 var_r3;
    u32 temp_r28;
    u32 temp_r28_2;
    u32 temp_r28_3;
    u32 var_r27_2;
    u32 var_r27_3;
    u32 temp_r30;
    u32 var_r30;

    var_r30 = M2C_FIELD(arg0, u32 *, 0x48);
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (fn_801D946C((void *) arg0, 5) == 0) {
        var_r27 = 1;
    } else {
        temp_r28 = fn_801DB178((void *) arg0, 6);
        var_r27 = temp_r28 | fn_801DB158(arg0, 6U);
    }
    if (fn_801D946C((void *) arg0, 6) == 0) {
        var_r0 = 1;
    } else {
        temp_r28_2 = fn_801DB178((void *) arg0, 7);
        var_r0 = temp_r28_2 | fn_801DB158(arg0, 7U);
    }
    if ((var_r27 == 0) || (var_r0 == 0)) {
        var_r0_2 = 0;
    } else {
        var_r0_2 = 1;
    }
    if (var_r0_2 == 0) {
        return var_r30;
    }
    if (((s32) M2C_FIELD(arg0, s32 *, 0xA18) == 1) && (fn_801CCB4C((s32) arg0, 1) == 0) && (fn_801CCBE0(arg0, 1U) == 0)) {
        M2C_FIELD(arg0, s32 *, 0xA18) = 0;
    }
    if (((s32) M2C_FIELD(arg0, s32 *, 0xA1C) == 1) && (fn_801CCB4C((s32) arg0, 2) == 0) && (fn_801CCBE0(arg0, 2U) == 0)) {
        M2C_FIELD(arg0, s32 *, 0xA1C) = 0;
    }
    fn_801D9334((void *) arg0, M2C_FIELD(arg0, s32 *, 0xA18), M2C_FIELD(arg0, s32 *, 0xA1C));
    if (((s32) M2C_FIELD(arg0, s32 *, 0xA1C) == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0xA40) == 2)) {
        fn_801D950C(arg0, 0xFU, 1U);
    }
    if (((s32) M2C_FIELD(arg0, s32 *, 0xA18) == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0xA40) == 1)) {
        fn_801D950C(arg0, 0xFU, 2U);
    }
    var_r3 = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA1C) == 1) {
        var_r3 |= 1;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xA18) == 1) {
        var_r3 |= 2;
    }
    switch (var_r3) {
    case 1:
        var_r27_2 = 1;
        break;
    case 2:
        var_r27_2 = 2;
        break;
    case 3:
        var_r27_2 = fn_801D946C((void *) arg0, 0x19);
        if ((var_r27_2 == 0) && ((fn_801DF7C8() != 0) || (fn_801D946C((void *) arg0, 0x48) == 0))) {
            var_r27_2 = 3;
        }
        break;
    default:
        var_r27_2 = 3;
        break;
    }
    fn_801D950C(arg0, 0x19U, var_r27_2);
    switch (temp_r31) {
    case 2:
        var_r30 = 2;
        break;
    case 3:
        var_r30 = 3;
        break;
    case 4:
    case 6:
        if ((s32) M2C_FIELD(arg0, s32 *, 0xA3C) == 0) {
            var_r0_3 = 1;
        } else {
            temp_r4 = M2C_FIELD(arg0, s32 *, 0xA18);
            if (temp_r4 == 0) {
                var_r0_3 = 1;
            } else if ((s32) M2C_FIELD(arg0, s32 *, 0xFD8) != 0) {
                var_r0_3 = 1;
            } else if ((s32) M2C_FIELD(arg0, s32 *, 0xFF4) >= (s32) M2C_FIELD(arg0, s32 *, 0xAB8)) {
                var_r0_3 = 1;
            } else {
                if (((s32) M2C_FIELD(arg0, s32 *, 0xA1C) == 0) && (temp_r4 == 0)) {
                    var_r27_3 = 1;
                } else {
                    var_r27_3 = 0;
                    temp_r28 = fn_801DB158(arg0, 6U);
                    temp_r28_2 = fn_801DB158(arg0, 7U);
                    switch (fn_801D946C((void *) arg0, 0x19)) {
                    case 1:
                        var_r27_3 = temp_r28_2;
                        break;
                    case 2:
                        var_r27_3 = temp_r28;
                        break;
                    case 3:
                        var_r27_3 = temp_r28_2 | temp_r28;
                        break;
                    case 0:
                        var_r27_3 = temp_r28_2 & temp_r28;
                        break;
                    }
                }
                if ((s32) var_r27_3 != 0) {
                    var_r0_3 = 1;
                } else {
                    var_r0_3 = 0;
                }
            }
        }
        if (var_r0_3 != 0) {
            fn_801DB198(arg0, 7U, 6U, 0U, 0U);
            var_r30 = 4;
        } else {
            var_r30 = 3;
        }
        break;
    }
    return var_r30;
}
