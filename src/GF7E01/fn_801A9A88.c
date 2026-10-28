#include "types.h"

u32 fn_801AA8A0(void *);                            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802192E8;

u32 fn_801A9A88(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK *(*temp_r12)(s32, M2C_UNK);
    M2C_UNK *(*temp_r12_2)(s32, M2C_UNK);
    M2C_UNK *(*temp_r12_3)(s32, M2C_UNK);
    M2C_UNK *var_r3;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r6;
    u32 temp_r7;

    var_r3 = &lbl_802192E8;
    if (arg0 == 0) {
        return fn_801AA8A0((u8 *)&lbl_802192E8 + 0x24C);
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 4) == 0) {
        return fn_801AA8A0((u8 *)&lbl_802192E8 + 0x278);
    }
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_r6 == 0) {
        return fn_801AA8A0((u8 *)&lbl_802192E8 + 0x2A4);
    }
    temp_r5 = M2C_FIELD(arg2, s32 *, 4);
    if (temp_r5 > 0) {
        temp_r7 = M2C_FIELD(arg2, u32 *, 0);
        if (temp_r7 == 0U) {
            return (u32) &lbl_802192E8;
        }
        if ((s32) arg1 == 0) {
            temp_r4 = ((M2C_FIELD(arg0, s32 *, 0x14) + temp_r6) - temp_r5) % temp_r6;
            if (temp_r4 == (s32) (((s32) temp_r7 - M2C_FIELD(arg0, s32 *, 0x1C)) % temp_r6)) {
                M2C_FIELD(arg0, s32 *, 0x14) = temp_r4;
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + M2C_FIELD(arg2, s32 *, 4));
            } else {
                temp_r12 = M2C_FIELD(arg0, M2C_UNK *(**)(s32, M2C_UNK), 0x38);
                if (temp_r12 != NULL) {
                    temp_r12(M2C_FIELD(arg0, s32 *, 0x3C), -3);
                }
            }
            temp_r3_2 = M2C_FIELD(arg2, s32 *, 4);
            M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) - temp_r3_2);
            return (u32) temp_r3_2;
        }
        if ((s32) arg1 == 1) {
            temp_r4_2 = ((M2C_FIELD(arg0, s32 *, 0x18) + temp_r6) - temp_r5) % temp_r6;
            if (temp_r4_2 == (s32) (((s32) temp_r7 - M2C_FIELD(arg0, s32 *, 0x1C)) % temp_r6)) {
                M2C_FIELD(arg0, s32 *, 0x18) = temp_r4_2;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + M2C_FIELD(arg2, s32 *, 4));
            } else {
                temp_r12_2 = M2C_FIELD(arg0, M2C_UNK *(**)(s32, M2C_UNK), 0x38);
                if (temp_r12_2 != NULL) {
                    temp_r12_2(M2C_FIELD(arg0, s32 *, 0x3C), -3);
                }
            }
            temp_r3 = M2C_FIELD(arg2, s32 *, 4);
            M2C_FIELD(arg0, s32 *, 0x30) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) - temp_r3);
            return (u32) temp_r3;
        }
        M2C_FIELD(arg2, s32 *, 4) = 0;
        M2C_FIELD(arg2, u32 *, 0) = 0U;
        temp_r12_3 = M2C_FIELD(arg0, M2C_UNK *(**)(s32, M2C_UNK), 0x38);
        if (temp_r12_3 != NULL) {
            var_r3 = temp_r12_3(M2C_FIELD(arg0, s32 *, 0x3C), -3);
        }
        /* Duplicate return node #23. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
