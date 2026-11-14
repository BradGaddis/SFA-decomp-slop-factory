#include "types.h"

extern void *lbl_6_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_6_data_4C;

s32 fn_6_9954(void *arg0, u32 arg6, u32 arg7) {
    s32 temp_r27;
    s32 temp_r28_2;
    s32 temp_r30;
    s8 var_r4_4;
    u32 temp_r28;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r4;
    u32 var_r4_2;
    u32 var_r4_3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r29;
    u8 temp_r3_2;
    u8 temp_r3_4;
    u8 temp_r3_6;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r4_3;

    temp_r29 = M2C_FIELD(arg0, u8 *, 0x13D);
    temp_r30 = (s8) M2C_FIELD(arg0, u8 *, 0x142) * 8;
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x141) / 12;
    temp_r28 = M2C_FIELD(arg0, u8 *, 0x141) / 12;
    temp_r27 = M2C_FIELD(arg0, u8 *, 0x141) % 12;
    temp_ret = fn_800A0984((u32) (s8) temp_r29, 1U, (u32) (M2C_FIELD(arg0, u8 *, 0x141) / 12) >> 0x1FU, temp_r6, temp_r6 >> 0x1FU, (u32) M2C_FIELD(arg0, u8 *, 0x141), arg6, arg7);
    temp_r3 = temp_ret;
    var_r4 = (u32) (u64) temp_ret;
    if (temp_r3 != 0) {
        var_r4 = (u32) lbl_6_bss_260;
        M2C_FIELD(var_r4, s32 *, 0xB0) = 0;
    }
    if (temp_r3 != 0) {
        temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x141);
        if (temp_r3_2 < 0x64U) {
            if (temp_r27 != 0) {
                M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_2 - 1);
            } else {
                temp_r4 = M2C_FIELD(arg0, u8 *, 0x141);
                temp_r0 = temp_r4 + 0xB;
                if (temp_r0 < (u32) (strlen(*((u8 *)&lbl_6_data_4C + temp_r30), (s32) var_r4) / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B))) {
                    M2C_FIELD(arg0, u8 *, 0x141) = temp_r0;
                } else {
                    M2C_FIELD(arg0, u8 *, 0x141) = (u8) ((strlen(*((u8 *)&lbl_6_data_4C + temp_r30), (s32) temp_r4) / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B)) - 1);
                }
            }
            goto block_65;
        }
        if (temp_r3_2 < 0xC8U) {
            if (temp_r3_2 >= 0x67U) {
                M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_2 - 1);
                goto block_65;
            }
            return -1;
        }
        if (temp_r3_2 >= 0xC9U) {
            M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_2 - 1);
        } else {
            M2C_FIELD(arg0, u8 *, 0x141) = 0x67U;
        }
        goto block_65;
    }
    temp_ret_2 = fn_800A0984((u32) (s8) temp_r29, 2U);
    temp_r3_3 = temp_ret_2;
    var_r4_2 = (u32) (u64) temp_ret_2;
    if (temp_r3_3 != 0) {
        var_r4_2 = (u32) lbl_6_bss_260;
        M2C_FIELD(var_r4_2, s32 *, 0xB0) = 0;
    }
    if (temp_r3_3 != 0) {
        temp_r3_4 = M2C_FIELD(arg0, u8 *, 0x141);
        if (temp_r3_4 < 0x64U) {
            if (temp_r27 == 0xB) {
                M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_4 - 0xB);
            } else {
                temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x141) + 1;
                if (temp_r0_2 < (u32) (strlen(*((u8 *)&lbl_6_data_4C + temp_r30), (s32) var_r4_2) / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B))) {
                    M2C_FIELD(arg0, u8 *, 0x141) = temp_r0_2;
                } else {
                    M2C_FIELD(arg0, u8 *, 0x141) = (u8) ((M2C_FIELD(arg0, u8 *, 0x141) / 12) * 0xC);
                }
            }
            goto block_65;
        }
        if (temp_r3_4 < 0xC8U) {
            if (temp_r3_4 <= 0x66U) {
                M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_4 + 1);
            } else {
                M2C_FIELD(arg0, u8 *, 0x141) = 0xC8U;
            }
            goto block_65;
        }
        if (temp_r3_4 <= 0xC8U) {
            M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_4 + 1);
            goto block_65;
        }
        return -1;
    }
    temp_r3_5 = fn_800A0984((u32) (s8) temp_r29, 8U);
    if (temp_r3_5 != 0) {
        M2C_FIELD(lbl_6_bss_260, s32 *, 0xB0) = 0;
    }
    if (temp_r3_5 != 0) {
        temp_r3_6 = M2C_FIELD(arg0, u8 *, 0x141);
        if (temp_r3_6 == 0x64) {
            M2C_FIELD(arg0, u8 *, 0x141) = 0x31U;
            goto block_65;
        }
        if (temp_r3_6 == 0x65) {
            M2C_FIELD(arg0, u8 *, 0x141) = 0x32U;
            goto block_65;
        }
        if (temp_r3_6 == 0x66) {
            M2C_FIELD(arg0, u8 *, 0x141) = 0x32U;
            goto block_65;
        }
        if (temp_r3_6 == 0x67) {
            M2C_FIELD(arg0, u8 *, 0x141) = 0x34U;
            goto block_65;
        }
        if (temp_r3_6 == 0xC8) {
            M2C_FIELD(arg0, u8 *, 0x141) = 0x37U;
            goto block_65;
        }
        if (temp_r3_6 == 0xC9) {
            M2C_FIELD(arg0, u8 *, 0x141) = 0x3AU;
            goto block_65;
        }
        if ((s32) temp_r28 != 0) {
            M2C_FIELD(arg0, u8 *, 0x141) = (u8) (temp_r3_6 - 0xC);
            goto block_65;
        }
        return -1;
    }
    temp_ret_3 = fn_800A0984((u32) (s8) temp_r29, 4U);
    temp_r3_7 = temp_ret_3;
    var_r4_3 = (u32) (u64) temp_ret_3;
    if (temp_r3_7 != 0) {
        var_r4_3 = (u32) lbl_6_bss_260;
        M2C_FIELD(var_r4_3, s32 *, 0xB0) = 0;
    }
    if (temp_r3_7 != 0) {
        temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x141);
        temp_r0_3 = temp_r4_2 + 0xC;
        if (temp_r0_3 < (u32) (strlen(*((u8 *)&lbl_6_data_4C + temp_r30), (s32) var_r4_3) / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B))) {
            M2C_FIELD(arg0, u8 *, 0x141) = temp_r0_3;
            goto block_65;
        }
        if (temp_r4_2 >= 0x64U) {
            return -1;
        }
        if (temp_r27 <= 2) {
            M2C_FIELD(arg0, u8 *, 0x141) = 0x66U;
        } else if (temp_r27 <= 5) {
            M2C_FIELD(arg0, u8 *, 0x141) = 0x67U;
        } else if (temp_r27 <= 8) {
            M2C_FIELD(arg0, u8 *, 0x141) = 0xC8U;
        } else {
            M2C_FIELD(arg0, u8 *, 0x141) = 0xC9U;
        }
block_65:
        temp_r4_3 = M2C_FIELD(arg0, u8 *, 0x142);
        temp_r28_2 = (s8) temp_r4_3 * 8;
        if ((u8) M2C_FIELD(arg0, u8 *, 0x141) < 0x64U) {
            var_r4_4 = (s8) M2C_FIELD(arg0, u8 *, 0x14B);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x141) >= (u32) (strlen(*((u8 *)&lbl_6_data_4C + temp_r28_2), (s32) temp_r4_3) / (u32) var_r4_4)) {
                do {
                    temp_r3_8 = strlen(*((u8 *)&lbl_6_data_4C + temp_r28_2), (s32) var_r4_4);
                    var_r4_4 = (s8) M2C_FIELD(arg0, u8 *, 0x141);
                    temp_r0_4 = var_r4_4 - 0xC;
                    M2C_FIELD(arg0, u8 *, 0x141) = temp_r0_4;
                } while (temp_r0_4 >= (u32) (temp_r3_8 / (u32) (s8) M2C_FIELD(arg0, u8 *, 0x14B)));
            }
        }
        return 1;
    }
    return 0;
}