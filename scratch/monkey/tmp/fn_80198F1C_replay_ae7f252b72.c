#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8034BABC;

    extern M2C_UNK fn_80198A24;
u32 fn_80198F1C(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK *var_r5;
    s32 *var_r3_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r26;
    s32 temp_r26_2;
    s32 temp_r3_4;
    s32 temp_r4;
    s32 var_ctr;
    s32 var_ctr_3;
    s32 var_r3;
    s32 var_r6;
    u32 temp_r27;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_ctr_2;
    u32 var_r4;
    u8 *temp_r3_3;
    u8 *temp_r31;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_6;
    u8 *var_r4_2;
    u8 *var_r5_2;

    var_r5 = &lbl_8034BABC;
    var_r3 = 0;
    temp_r26 = M2C_FIELD(arg2, M2C_UNK *, 0);
    var_ctr = 2;
loop_1:
    if ((s8) M2C_FIELD(var_r5, u8 *, 0) != 0) {
        var_r3 += 1;
        temp_r5 = (unsigned char *) (var_r5 + 0xA8);
        if ((s8) M2C_FIELD(var_r5, u8 *, 0xA8) != 0) {
            var_r3 += 1;
            temp_r5_2 = temp_r5 + 0xA8;
            if ((s8) M2C_FIELD(temp_r5, u8 *, 0xA8) != 0) {
                var_r3 += 1;
                temp_r5_3 = temp_r5_2 + 0xA8;
                if ((s8) M2C_FIELD(temp_r5_2, u8 *, 0xA8) != 0) {
                    var_r3 += 1;
                    temp_r5_4 = temp_r5_3 + 0xA8;
                    if ((s8) M2C_FIELD(temp_r5_3, u8 *, 0xA8) != 0) {
                        var_r3 += 1;
                        temp_r5_5 = temp_r5_4 + 0xA8;
                        if ((s8) M2C_FIELD(temp_r5_4, u8 *, 0xA8) != 0) {
                            var_r3 += 1;
                            temp_r5_6 = temp_r5_5 + 0xA8;
                            if ((s8) M2C_FIELD(temp_r5_5, u8 *, 0xA8) != 0) {
                                var_r3 += 1;
                                if ((s8) M2C_FIELD(temp_r5_6, u8 *, 0xA8) != 0) {
                                    var_r5 = (int *) (temp_r5_6 + 0xA8 + 0xA8);
                                    var_r3 += 1;
                                    var_ctr -= 1;
                                    if (var_ctr != 0) {
                                        goto loop_1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (var_r3 == 0x10) {
        return 0U;
    }
    temp_r31 = (u8 *)&lbl_8034BABC + (var_r3 * 0xA8);
    temp_r27 = fn_801A98C8(temp_r26);
    temp_r3 = fn_801A9854(temp_r26);
    temp_r26_2 = (s32) ((temp_r3 >> 0x1FU) + temp_r3) >> 1;
    temp_r3_2 = fn_801A97E0(temp_r26);
    M2C_FIELD(temp_r31, u8 **, 4) = (unsigned char *) (fn_8019D228((s32) arg1, (s32) temp_r27, temp_r26_2, temp_r26_2 + ((s32) ((temp_r3_2 >> 0x1FU) + temp_r3_2) >> 1)));
    temp_r3_3 = M2C_FIELD(temp_r31, u8 **, 4);
    if (temp_r3_3 == NULL) {
        return 0U;
    }
    fn_8019C4C0(temp_r3_3, (s32) fn_80198A24, (s32) temp_r31);
    M2C_FIELD(temp_r31, u32 *, 8) = arg0;
    var_r6 = 0;
    M2C_FIELD(temp_r31, s8 *, 2) = (s8) arg1;
    if ((s32) arg1 > 0) {
        temp_r3_4 = arg1 - 8;
        if ((s32) arg1 > 8) {
            var_r4 = arg2;
            var_r5_2 = temp_r31;
            var_ctr_2 = (u32) (temp_r3_4 + 7) >> 3U;
            if (temp_r3_4 > 0) {
                do {
                    var_r6 += 8;
                    M2C_FIELD(var_r5_2, s32 *, 0xC) = (s32) M2C_FIELD(var_r4, s32 *, 0);
                    M2C_FIELD(var_r5_2, s32 *, 0x10) = (s32) M2C_FIELD(var_r4, s32 *, 4);
                    M2C_FIELD(var_r5_2, s32 *, 0x14) = (s32) M2C_FIELD(var_r4, s32 *, 8);
                    M2C_FIELD(var_r5_2, s32 *, 0x18) = (s32) M2C_FIELD(var_r4, s32 *, 0xC);
                    M2C_FIELD(var_r5_2, s32 *, 0x1C) = (s32) M2C_FIELD(var_r4, s32 *, 0x10);
                    M2C_FIELD(var_r5_2, s32 *, 0x20) = (s32) M2C_FIELD(var_r4, s32 *, 0x14);
                    M2C_FIELD(var_r5_2, s32 *, 0x24) = (s32) M2C_FIELD(var_r4, s32 *, 0x18);
                    temp_r0 = M2C_FIELD(var_r4, s32 *, 0x1C);
                    var_r4 += 0x20;
                    M2C_FIELD(var_r5_2, s32 *, 0x28) = temp_r0;
                    var_r5_2 += 0x20;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        temp_r4 = var_r6 * 4;
        var_r3_2 = (int *) (arg2 + temp_r4);
        var_r4_2 = temp_r31 + temp_r4;
        var_ctr_3 = arg1 - var_r6;
        if (var_r6 < (s32) arg1) {
            do {
                temp_r0_2 = *var_r3_2;
                var_r3_2 += 4;
                M2C_FIELD(var_r4_2, s32 *, 0xC) = temp_r0_2;
                var_r4_2 += 4;
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
        }
    }
    M2C_FIELD(temp_r31, s8 *, 1) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x30) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x34) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x38) = 0x7FFFFFFF;
    M2C_FIELD(temp_r31, s32 *, 0x3C) = -1;
    M2C_FIELD(temp_r31, s32 *, 0x40) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x44) = 0;
    M2C_FIELD(temp_r31, s8 *, 3) = 0;
    M2C_FIELD(temp_r31, s32 *, 0xA0) = 0;
    M2C_FIELD(temp_r31, s32 *, 0xA4) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x48) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x4C) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x50) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x54) = 0;
    M2C_FIELD(temp_r31, s8 *, 0) = 1;
    return (u32) temp_r31;
}
