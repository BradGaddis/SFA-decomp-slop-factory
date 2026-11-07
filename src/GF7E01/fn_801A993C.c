#pragma opt_propagation off
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802194DC;
__declspec(section ".data") extern M2C_UNK lbl_80219508;

u32 fn_801A993C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK (*temp_r12)(s32, M2C_UNK);
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    u32 var_r29;
    u32 var_r30;

    fn_801A8D30();
    if (arg0 == 0) {
        fn_801AA8A0((s32) &lbl_802194DC);
        var_r30 = 0;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0((s32) &lbl_80219508);
        var_r30 = 0;
    } else {
        if ((s32) arg1 == 0) {
            temp_r3 = M2C_FIELD(arg0, s32 *, 0x10);
            var_r0 = M2C_FIELD(arg0, s32 *, 0x24) + (M2C_FIELD(arg0, s32 *, 0x20) - M2C_FIELD(arg0, s32 *, 0x14));
            if (temp_r3 < var_r0) {
                var_r0 = temp_r3;
            }
            var_r29 = arg2;
            if (var_r0 < (s32) arg2) {
                var_r29 = (u32) var_r0;
            }
        } else if ((s32) arg1 == 1) {
            temp_r3_2 = M2C_FIELD(arg0, s32 *, 0xC);
            var_r0_2 = M2C_FIELD(arg0, s32 *, 0x24) + (M2C_FIELD(arg0, s32 *, 0x20) - M2C_FIELD(arg0, s32 *, 0x18));
            if (temp_r3_2 < var_r0_2) {
                var_r0_2 = temp_r3_2;
            }
            var_r29 = arg2;
            if (var_r0_2 < (s32) arg2) {
                var_r29 = (u32) var_r0_2;
            }
        } else {
            temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x38);
            var_r29 = 0;
            if (temp_r12 != NULL) {
                temp_r12(M2C_FIELD(arg0, s32 *, 0x3C), -3);
            }
        }
        M2C_FIELD(arg3, M2C_UNK *, 0) = var_r29;
        if ((s32) var_r29 != (s32) arg2) {
            var_r30 = 0;
        } else {
            var_r30 = 1;
        }
    }
    fn_801A8CE4();
    return var_r30;
}
