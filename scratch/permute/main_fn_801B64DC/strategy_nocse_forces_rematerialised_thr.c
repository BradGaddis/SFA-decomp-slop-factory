#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036A4F0;
__declspec(section ".data") extern M2C_UNK lbl_8036A530;

void fn_801B64DC(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK sp8;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_2;
    s32 temp_r0;
    s32 temp_r28;
    s32 temp_r30;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r30;
    s32 var_r30_10;
    s32 var_r30_11;
    s32 var_r30_12;
    s32 var_r30_2;
    s32 var_r30_3;
    s32 var_r30_4;
    s32 var_r30_5;
    s32 var_r30_6;
    s32 var_r30_7;
    s32 var_r30_8;
    s32 var_r30_9;
    u32 *var_r28;
    u32 var_r0;
    u32 var_r29;
    u32 var_r29_10;
    u32 var_r29_11;
    u32 var_r29_12;
    u32 var_r29_2;
    u32 var_r29_3;
    u32 var_r29_4;
    u32 var_r29_5;
    u32 var_r29_6;
    u32 var_r29_7;
    u32 var_r29_8;
    u32 var_r29_9;
    u32 var_r31;
    u32 var_r3;
    u32 var_r5;
    u32 var_r5_2;
    u32 var_r5_3;
    u32 var_r5_4;
    u8 temp_r0_2;
    u8 temp_r0_3;
    void *temp_r3;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r7;

    M2C_FIELD(arg0, s32 *, 0x1334) = 1;
    M2C_FIELD(arg0, s32 *, 0x204) = (s32) (M2C_FIELD(arg0, s32 *, 0x204) + 1);
    temp_r7 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r7, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32, void *), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308, temp_r7);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1308);
    temp_r28 = temp_r0 & 0xFFFFFFFC;
    var_r3 = M2C_FIELD(temp_r28, u32 *, 4);
    temp_r30 = (temp_r0 - temp_r28) * 8;
    if (temp_r30 != 0) {
        var_r3 <<= temp_r30;
    }
    var_r31 = M2C_FIELD(temp_r28, u32 *, 8);
    var_r28 = (unsigned int *) (temp_r28 + 0xC);
    if (temp_r30 >= 0x14) {
        var_r30 = temp_r30 - 0x14;
        if (var_r30 != 0) {
            M2C_FIELD(arg0, u32 *, 0x1D0) = (u32) ((u32) (var_r3 | (var_r31 >> (0xC - var_r30))) >> 0x14U);
            var_r29 = var_r31 << var_r30;
        } else {
            var_r29 = var_r31;
            M2C_FIELD(arg0, u32 *, 0x1D0) = (u32) (var_r3 >> 0x14U);
        }
        var_r31 = M2C_FIELD(temp_r28, u32 *, 0xC);
        var_r28 += 4;
    } else {
        var_r29 = var_r3 << 0xC;
        M2C_FIELD(arg0, u32 *, 0x1D0) = (u32) (var_r3 >> 0x14U);
        var_r30 = temp_r30 + 0xC;
    }
    if (var_r30 >= 0x14) {
        var_r30_2 = var_r30 - 0x14;
        if (var_r30_2 != 0) {
            M2C_FIELD(arg0, u32 *, 0x1D4) = (u32) ((u32) (var_r29 | (var_r31 >> (0xC - var_r30_2))) >> 0x14U);
            var_r29_2 = var_r31 << var_r30_2;
        } else {
            var_r29_2 = var_r31;
            M2C_FIELD(arg0, u32 *, 0x1D4) = (u32) (var_r29 >> 0x14U);
        }
        var_r31 = *var_r28;
        var_r28 += 4;
    } else {
        var_r29_2 = var_r29 << 0xC;
        M2C_FIELD(arg0, u32 *, 0x1D4) = (u32) (var_r29 >> 0x14U);
        var_r30_2 = var_r30 + 0xC;
    }
    if (var_r30_2 >= 0x1C) {
        var_r30_3 = var_r30_2 - 0x1C;
        if (var_r30_3 != 0) {
            M2C_FIELD(arg0, u32 *, 0x2A4) = (u32) ((u32) (var_r29_2 | (var_r31 >> (4 - var_r30_3))) >> 0x1CU);
            var_r29_3 = var_r31 << var_r30_3;
        } else {
            var_r29_3 = var_r31;
            M2C_FIELD(arg0, u32 *, 0x2A4) = (u32) (var_r29_2 >> 0x1CU);
        }
        var_r31 = *var_r28;
        var_r28 += 4;
    } else {
        var_r29_3 = var_r29_2 * 0x10;
        M2C_FIELD(arg0, u32 *, 0x2A4) = (u32) (var_r29_2 >> 0x1CU);
        var_r30_3 = var_r30_2 + 4;
    }
    if (0x1C <= var_r30_3) {
        var_r30_4 = var_r30_3 - 0x1C;
        if (var_r30_4 != 0) {
            var_r0 = (u32) (var_r29_3 | (var_r31 >> (4 - var_r30_4))) >> 0x1CU;
            var_r29_4 = var_r31 << var_r30_4;
        } else {
            var_r0 = var_r29_3 >> 0x1CU;
            var_r29_4 = var_r31;
        }
        var_r31 = *var_r28;
        var_r28 += 4;
    } else {
        var_r0 = var_r29_3 >> 0x1CU;
        var_r29_4 = var_r29_3 * 0x10;
        var_r30_4 = var_r30_3 + 4;
    }
    M2C_FIELD(arg0, u32 *, 0x1E0) = var_r0;
    if (var_r30_4 >= 0xE) {
        var_r30_5 = var_r30_4 - 0xE;
        if (var_r30_5 != 0) {
            M2C_FIELD(arg0, u32 *, 0x2A8) = (u32) ((u32) (var_r29_4 | (var_r31 >> (0x12 - var_r30_5))) >> 0xEU);
            var_r29_5 = var_r31 << var_r30_5;
        } else {
            var_r29_5 = var_r31;
            M2C_FIELD(arg0, u32 *, 0x2A8) = (u32) (var_r29_4 >> 0xEU);
        }
        var_r31 = *var_r28;
        var_r28 += 4;
    } else {
        var_r29_5 = var_r29_4 << 0x12;
        M2C_FIELD(arg0, u32 *, 0x2A8) = (u32) (var_r29_4 >> 0xEU);
        var_r30_5 = var_r30_4 + 0x12;
    }
    var_r30_6 = var_r30_5 + 1;
    if (var_r30_6 >= 0x20) {
        var_r30_6 -= 0x20;
        var_r29_6 = var_r31 << var_r30_6;
        var_r31 = *var_r28;
        var_r28 += 4;
    } else {
        var_r29_6 = var_r29_5 * 2;
    }
    if (var_r30_6 >= 0x16) {
        var_r30_7 = var_r30_6 - 0x16;
        if (var_r30_7 != 0) {
            M2C_FIELD(arg0, u32 *, 0x2AC) = (u32) ((u32) (var_r29_6 | (var_r31 >> (0xA - var_r30_7))) >> 0x16U);
            var_r29_7 = var_r31 << var_r30_7;
        } else {
            var_r29_7 = var_r31;
            M2C_FIELD(arg0, u32 *, 0x2AC) = (u32) (var_r29_6 >> 0x16U);
        }
        var_r31 = *var_r28;
        var_r28 += 4;
    } else {
        var_r29_7 = var_r29_6 << 0xA;
        M2C_FIELD(arg0, u32 *, 0x2AC) = (u32) (var_r29_6 >> 0x16U);
        var_r30_7 = var_r30_6 + 0xA;
    }
    M2C_FIELD(arg0, u32 *, 0x2B0) = (u32) (var_r29_7 >> 0x1FU);
    if (var_r30_7 == 0x1F) {
        var_r29_8 = var_r31;
        var_r31 = *var_r28;
        var_r30_8 = 0;
        var_r28 += 4;
    } else {
        var_r29_8 = var_r29_7 * 2;
        var_r30_8 = var_r30_7 + 1;
    }
    if (var_r30_8 == 0x1F) {
        var_r29_9 = var_r31;
        var_r31 = *var_r28;
        var_r30_9 = 0;
        var_r28 += 4;
    } else {
        var_r29_9 = var_r29_8 * 2;
        var_r30_9 = var_r30_8 + 1;
    }
    if ((u32) (var_r29_8 >> 0x1FU) != 0) {
        var_r4 = &lbl_8036A530;
        var_ctr = 0x20;
        do {
            if (var_r30_9 >= 0x18) {
                var_r30_10 = var_r30_9 - 0x18;
                if (var_r30_10 != 0) {
                    var_r5 = (u32) (var_r29_9 | (var_r31 >> (8 - var_r30_10))) >> 0x18U;
                    var_r29_10 = var_r31 << var_r30_10;
                } else {
                    var_r5 = var_r29_9 >> 0x18U;
                    var_r29_10 = var_r31;
                }
                var_r31 = *var_r28;
                var_r28 += 4;
            } else {
                var_r5 = var_r29_9 >> 0x18U;
                var_r29_10 = var_r29_9 << 8;
                var_r30_10 = var_r30_9 + 8;
            }
            M2C_FIELD(arg0 + ((s8) M2C_FIELD(var_r4, u8 ***, 0) + 0xC80), M2C_UNK *, 0) = (s8) var_r5;
            if (var_r30_10 >= 0x18) {
                var_r30_9 = var_r30_10 - 0x18;
                if (var_r30_9 != 0) {
                    var_r5_2 = (u32) (var_r29_10 | (var_r31 >> (8 - var_r30_9))) >> 0x18U;
                    var_r29_9 = var_r31 << var_r30_9;
                } else {
                    var_r5_2 = var_r29_10 >> 0x18U;
                    var_r29_9 = var_r31;
                }
                var_r31 = *var_r28;
                var_r28 += 4;
            } else {
                var_r5_2 = var_r29_10 >> 0x18U;
                var_r29_9 = var_r29_10 << 8;
                var_r30_9 = var_r30_10 + 8;
            }
            temp_r0_2 = M2C_FIELD(var_r4, u8 *, 1);
            var_r4 = var_r4 + 1 + 1;
            M2C_FIELD(arg0 + ((s8) temp_r0_2 + 0xC80), M2C_UNK *, 0) = (s8) var_r5_2;
            var_ctr -= 1;
        } while (var_ctr != 0);
    } else {
        fn_801DF4C0(arg0 + 0xC80, (u32) &lbl_8036A4F0, 0x10U, ((s32)0));
    }
    if (var_r30_9 == 0x1F) {
        var_r29_11 = var_r31;
        var_r31 = *var_r28;
        var_r30_11 = 0;
        var_r28 += 4;
    } else {
        var_r29_11 = var_r29_9 * 2;
        var_r30_11 = var_r30_9 + 1;
    }
    if ((u32) (var_r29_9 >> 0x1FU) != 0) {
        var_r4_2 = &lbl_8036A530;
        var_ctr_2 = 0x20;
        do {
            if (var_r30_11 >= 0x18) {
                var_r30_12 = var_r30_11 - 0x18;
                if (var_r30_12 != 0) {
                    var_r5_3 = (u32) (var_r29_11 | (var_r31 >> (8 - var_r30_12))) >> 0x18U;
                    var_r29_12 = var_r31 << var_r30_12;
                } else {
                    var_r5_3 = var_r29_11 >> 0x18U;
                    var_r29_12 = var_r31;
                }
                var_r31 = *var_r28;
                var_r28 += 4;
            } else {
                var_r5_3 = var_r29_11 >> 0x18U;
                var_r29_12 = var_r29_11 << 8;
                var_r30_12 = var_r30_11 + 8;
            }
            M2C_FIELD(arg0 + ((s8) M2C_FIELD(var_r4_2, u8 ***, 0) + 0xCC0), M2C_UNK *, 0) = (s8) var_r5_3;
            keep the source, add -opt nocse so 0x18 is reloaded per chain {
                var_r30_11 = var_r30_12 - 0x18;
                if (var_r30_11 != 0) {
                    var_r5_4 = (u32) (var_r29_12 | (var_r31 >> (8 - var_r30_11))) >> 0x18U;
                    var_r29_11 = var_r31 << var_r30_11;
                } else {
                    var_r5_4 = var_r29_12 >> 0x18U;
                    var_r29_11 = var_r31;
                }
                var_r31 = *var_r28;
                var_r28 += 4;
            } else {
                var_r5_4 = var_r29_12 >> 0x18U;
                var_r29_11 = var_r29_12 << 8;
                var_r30_11 = var_r30_12 + 8;
            }
            temp_r0_3 = M2C_FIELD(var_r4_2, u8 *, 1);
            var_r4_2 = var_r4_2 + 1 + 1;
            M2C_FIELD(arg0 + ((s8) temp_r0_3 + 0xCC0), M2C_UNK *, 0) = (s8) var_r5_4;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
    } else {
        fn_801DF584(arg0 + 0xCC0, 0x10101010, 0x10);
    }
    temp_r3 = (void *) (arg0 + 0x1308);
    M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) ((s32) (M2C_FIELD(arg0, u32 *, 0x1D0) + 0xF) >> 4);
    M2C_FIELD(arg0, s32 *, 0x1DC) = (s32) ((s32) (M2C_FIELD(arg0, u32 *, 0x1D4) + 0xF) >> 4);
    M2C_FIELD(arg0, s32 *, 0x340) = (s32) ((M2C_FIELD(arg0, s32 *, 0x1DC) * M2C_FIELD(arg0, s32 *, 0x1D8)) - 1);
    M2C_FIELD(arg0, u32 *, 0x218) = (u32) M2C_FIELD(arg0, u32 *, 0x2A8);
    M2C_FIELD(arg0, u32 *, 0x21C) = (u32) M2C_FIELD(arg0, u32 *, 0x2AC);
    M2C_FIELD(arg0, s8 *, 0x229) = (s8) M2C_FIELD(arg0, u32 *, 0x2A4);
    M2C_FIELD(arg0, s8 *, 0x22A) = (s8) M2C_FIELD(arg0, u32 *, 0x2B0);
    fn_801AA83C(temp_r3, ((var_r28 + ((s32) (var_r30_11 + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308), temp_r3, &sp8);
    temp_r6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, s32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6);
    temp_r6_2 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK *, void *), 0x1C)(arg1, 1, &sp8, temp_r6_2);
}
