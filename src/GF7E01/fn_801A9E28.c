#include "types.h"

__declspec(section ".data") extern u8 lbl_802192E8[];

void fn_801A9E28(u32 arg0, u32 arg1, u32 arg2, s32 *arg3) {
    M2C_UNK (*temp_r12)(s32, M2C_UNK);
    s32 temp_r0_2;
    s32 temp_r0;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 var_r0;
    s32 var_r0_2;
    u32 var_r5;
    u8 *base;

    var_r5 = arg2;
    base = lbl_802192E8;
    if (arg0 == 0) {
        fn_801AA8A0((s32) (base + 0x320));
        return;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        fn_801AA8A0((s32) (base + 0x34C));
        return;
    }
    temp_r7 = M2C_FIELD(arg0, s32 *, 0x20);
    if (!temp_r7) {
        fn_801AA8A0((s32) (base + 0x378));
        return;
    }
    if ((s32) arg1 == 0) {
        temp_r7_2 = M2C_FIELD(arg0, s32 *, 0x10);
        var_r0 = M2C_FIELD(arg0, s32 *, 0x24) + (temp_r7 - M2C_FIELD(arg0, s32 *, 0x14));
        if (temp_r7_2 < var_r0) {
            var_r0 = temp_r7_2;
        }
        arg3[1] = var_r0;
        temp_r0 = arg3[1];
        if (temp_r0 < (s32) var_r5) {
            var_r5 = (u32) temp_r0;
        }
        arg3[1] = var_r5;
        arg3[0] = M2C_FIELD(arg0, s32 *, 0x1C) + M2C_FIELD(arg0, s32 *, 0x14);
        M2C_FIELD(arg0, s32 *, 0x14) = (s32) ((M2C_FIELD(arg0, s32 *, 0x14) + arg3[1]) % M2C_FIELD(arg0, s32 *, 0x20));
        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - arg3[1]);
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) + arg3[1]);
        return;
    }
    if ((s32) arg1 == 1) {
        temp_r7_3 = M2C_FIELD(arg0, s32 *, 0xC);
        var_r0_2 = M2C_FIELD(arg0, s32 *, 0x24) + (temp_r7 - M2C_FIELD(arg0, s32 *, 0x18));
        if (temp_r7_3 < var_r0_2) {
            var_r0_2 = temp_r7_3;
        }
        arg3[1] = var_r0_2;
        temp_r0_2 = arg3[1];
        if (temp_r0_2 < (s32) var_r5) {
            var_r5 = (u32) temp_r0_2;
        }
        arg3[1] = var_r5;
        arg3[0] = M2C_FIELD(arg0, s32 *, 0x1C) + M2C_FIELD(arg0, s32 *, 0x18);
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) ((M2C_FIELD(arg0, s32 *, 0x18) + arg3[1]) % M2C_FIELD(arg0, s32 *, 0x20));
        M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - arg3[1]);
        M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) + arg3[1]);
        return;
    }
    arg3[1] = 0;
    arg3[0] = 0;
    temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 0x38);
    if (temp_r12 != NULL) {
        temp_r12(M2C_FIELD(arg0, s32 *, 0x3C), -3);
    }
}
