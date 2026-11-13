#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

void fn_801D95B8(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r28;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r30;
    u32 *var_r29;
    u32 temp_r31;

    if (arg0 == 0) {
        temp_r28 = arg1 * 4;
        var_r30 = 0;
        var_r29 = (unsigned int *) ((u8 *)&lbl_8036C3E8 + 0x204);
        do {
            temp_r31 = *var_r29;
            if (temp_r31 != 0U) {
                if (((s32) arg1 == 6) && ((s32) arg2 == 1) && (fn_801DB13C((s32) temp_r31, 3) == 0)) {
                    var_r0 = 0;
                } else if (((s32) arg1 == 5) && ((s32) arg2 == 1) && (fn_801DB13C((s32) temp_r31, 2) == 0)) {
                    var_r0 = 0;
                } else {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    M2C_FIELD(temp_r28 + (temp_r31 + 0xA04), M2C_UNK *, 0) = arg2;
                }
            }
            var_r30 += 1;
            var_r29 += 4;
        } while (var_r30 < 8);
        *((u8 *)&temp_r28 + lbl_8036C3E8) = arg2;
    } else {
        if (fn_801CEA44((s32) arg0) != 0) {
            fn_801CEB3C(0, -0xFFFEEE);
            return;
        }
        if (((s32) arg1 == 6) && ((s32) arg2 == 1) && (fn_801DB13C((s32) arg0, 3) == 0)) {
            var_r0_2 = 0;
        } else if (((s32) arg1 == 5) && ((s32) arg2 == 1) && (fn_801DB13C((s32) arg0, 2) == 0)) {
            var_r0_2 = 0;
        } else {
            var_r0_2 = 1;
        }
        if (var_r0_2) {
            M2C_FIELD((arg0 + (arg1 * 4)), u32 *, 0xA04) = arg2;
        }
        if (((s32) arg1 == 6) && ((s32) arg2 == 1) && (fn_801DB13C((s32) arg0, 3) == 0)) {
            var_r0_3 = 0;
        } else if (((s32) arg1 == 5) && ((s32) arg2 == 1) && (fn_801DB13C((s32) arg0, 2) == 0)) {
            var_r0_3 = 0;
        } else {
            var_r0_3 = 1;
        }
        if (var_r0_3 != 0) {
            M2C_FIELD((arg0 + (arg1 * 4)), u32 *, 0xB94) = arg2;
        }
    }
}
