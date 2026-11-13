#include "types.h"

extern s32 fn_801B3AB0();                /* extern */
__declspec(section ".data") extern u8 lbl_8036C13C[];
__declspec(section ".data") extern u8 lbl_8036C148[];
__declspec(section ".data") extern u8 lbl_8036C150[];
__declspec(section ".data") extern u8 lbl_8036C154[];

u32 fn_801B3474(u32 arg0, u32 arg1) {
    M2C_UNK sp10;
    M2C_UNK sp8;
    s16 temp_r3_4;
    s16 temp_r3_5;
    s16 var_r5_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r27_3;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r6_2;
    s32 var_r27;
    s32 var_r31;
    u32 *var_r28;
    u32 temp_r3_6;
    u32 var_r0;
    u32 var_r29;
    u32 var_r30;
    u32 var_r3;
    u32 var_r4;
    u32 var_r4_2;
    u32 var_r4_3;
    u32 var_r5;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r6;
    void *temp_r6_3;
    void *temp_r6_4;
    void *temp_r6_5;

    var_r27 = 1;
    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1308);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x1310);
    temp_r28 = temp_r0 & 0xFFFFFFFC;
    temp_r31 = (temp_r0 - temp_r28) * 8;
    var_r29 = M2C_FIELD(temp_r28, u32 *, 4);
    var_r28 = (unsigned int *) (temp_r28 + 8);
    var_r31 = temp_r31 + temp_r3;
    if (var_r31 >= 0x20) {
        var_r31 -= 0x20;
        var_r30 = var_r29 << var_r31;
        var_r29 = M2C_FIELD(temp_r28, u32 *, 8);
        var_r28 += 4;
    } else {
        var_r30 = (M2C_FIELD(temp_r28, s32 *, 0) << temp_r31) << temp_r3;
    }
loop_3:
    var_r3 = var_r30 >> 9U;
    if (var_r31 > 9) {
        var_r3 |= var_r29 >> (0x29 - var_r31);
    }
    if (var_r3 != 0) {
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x334);
loop_7:
        var_r5 = var_r30 >> 0x15U;
        if (var_r31 > 0x15) {
            var_r5 |= var_r29 >> (0x35 - var_r31);
        }
        if ((var_r5 >> 7U) == 0) {
            var_r5_2 = M2C_FIELD(lbl_8036C154 + (var_r5 * 2), M2C_UNK *, 0);
        } else {
            var_r5_2 = M2C_FIELD(lbl_8036C150 + ((var_r5 >> 5U) & 0x07FFFFFE), M2C_UNK *, 0);
        }
        temp_r3_2 = var_r5_2 & 0xF;
        var_r31 += temp_r3_2;
        if (var_r31 >= 0x20) {
            var_r31 -= 0x20;
            var_r30 = var_r29 << var_r31;
            var_r29 = *var_r28;
            var_r28 += 4;
        } else {
            var_r30 <<= temp_r3_2;
        }
        temp_r6_2 = (s32) (u8) ((u32) var_r5_2 >> 2U) >> 2;
        if (temp_r6_2 == 0x22) {
            goto loop_7;
        }
        if (temp_r6_2 == 0x23) {
            M2C_FIELD(arg0, s32 *, 0x334) = (s32) (M2C_FIELD(arg0, s32 *, 0x334) + 0x21);
            goto loop_7;
        }
        if (temp_r6_2 == 0x24) {
            var_r4 = -2U;
        } else {
            M2C_FIELD(arg0, s32 *, 0x334) = (s32) (M2C_FIELD(arg0, s32 *, 0x334) + temp_r6_2);
            M2C_FIELD(arg0, u32 *, 0x344) = (u32) ((u32) var_r5_2 >> 0xAU);
            temp_r4 = M2C_FIELD(arg0, s32 *, 0x334);
            if (temp_r4 > (s32) M2C_FIELD(arg0, s32 *, 0x340)) {
                var_r4 = -2U;
            } else {
                var_r4 = temp_r4 - temp_r0_2;
                M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) + var_r4);
loop_24:
                temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x1D8);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x33C) >= temp_r3_3) {
                    M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) - temp_r3_3);
                    M2C_FIELD(arg0, s32 *, 0x338) = (s32) (M2C_FIELD(arg0, s32 *, 0x338) + 1);
                    goto loop_24;
                }
            }
        }
        if ((u32) (var_r4 + 0x10000) != -2U) {
            if (var_r27 == 0) {
                if (var_r4 > 1U) {
                    M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x2C4)(arg0);
                    M2C_FIELD(arg0, s32 *, 0x34C) = 0x400;
                    M2C_FIELD(arg0, s32 *, 0x354) = 0x400;
                    M2C_FIELD(arg0, s32 *, 0x350) = 0x400;
                }
            }
            if (!(M2C_FIELD(arg0, u32 *, 0x344) & 0x20)) {
                var_r4_2 = var_r30 >> 0x1AU;
                if (var_r31 > 0x1A) {
                    var_r4_2 |= var_r29 >> (0x3A - var_r31);
                }
                temp_r3_4 = M2C_FIELD(lbl_8036C148 + (var_r4_2 * 2), M2C_UNK *, 0);
                var_r31 += (u8) temp_r3_4;
                M2C_FIELD(arg0, u32 *, 0x344) = (u32) ((u32) temp_r3_4 >> 8U);
                if (var_r31 >= 0x20) {
                    var_r31 -= 0x20;
                    var_r30 = var_r29 << var_r31;
                    var_r29 = *var_r28;
                    var_r28 += 4;
                } else {
                    var_r30 <<= (u8) temp_r3_4;
                }
            }
            if (M2C_FIELD(arg0, u32 *, 0x344) & 0x10) {
                if (var_r31 >= 0x1B) {
                    var_r31 -= 0x1B;
                    if (var_r31 != 0) {
                        var_r0 = (u32) (var_r30 | (var_r29 >> (5 - var_r31))) >> 0x1BU;
                        var_r30 = var_r29 << var_r31;
                    } else {
                        var_r0 = var_r30 >> 0x1BU;
                        var_r30 = var_r29;
                    }
                    var_r29 = *var_r28;
                    var_r28 += 4;
                } else {
                    var_r0 = var_r30 >> 0x1BU;
                    var_r30 <<= 5;
                    var_r31 += 5;
                }
                M2C_FIELD(arg0, u32 *, 0x2E8) = var_r0;
            }
            if (M2C_FIELD(arg0, u32 *, 0x344) & 8) {
                M2C_FIELD(arg0, u32 *, 0) = var_r30;
                M2C_FIELD(arg0, u32 *, 4) = var_r29;
                M2C_FIELD(arg0, s32 *, 8) = var_r31;
                M2C_FIELD(arg0, u32 **, 0xC) = var_r28;
                temp_r27 = fn_801B3AB0(arg0, arg0 + 0x2EC, arg0 + 0x304, arg0 + 0x2FC);
                var_r30 = M2C_FIELD(arg0, u32 *, 0);
                var_r29 = M2C_FIELD(arg0, u32 *, 4);
                var_r31 = M2C_FIELD(arg0, s32 *, 8);
                var_r28 = M2C_FIELD(arg0, u32 **, 0xC);
                if ((temp_r27 | fn_801B3AB0(arg0, arg0 + 0x2EC, arg0 + 0x308, arg0 + 0x300)) == 0) {
                    goto block_45;
                }
            } else {
block_45:
                if (M2C_FIELD(arg0, u32 *, 0x344) & 4) {
                    M2C_FIELD(arg0, u32 *, 0) = var_r30;
                    M2C_FIELD(arg0, u32 *, 4) = var_r29;
                    M2C_FIELD(arg0, s32 *, 8) = var_r31;
                    M2C_FIELD(arg0, u32 **, 0xC) = var_r28;
                    temp_r27_2 = fn_801B3AB0(arg0, arg0 + 0x310, arg0 + 0x328, arg0 + 0x320);
                    var_r30 = M2C_FIELD(arg0, u32 *, 0);
                    var_r29 = M2C_FIELD(arg0, u32 *, 4);
                    var_r31 = M2C_FIELD(arg0, s32 *, 8);
                    var_r28 = M2C_FIELD(arg0, u32 **, 0xC);
                    if ((temp_r27_2 | fn_801B3AB0(arg0, arg0 + 0x310, arg0 + 0x32C, arg0 + 0x324)) == 0) {
                        goto block_47;
                    }
                } else {
block_47:
                    if (M2C_FIELD(arg0, u32 *, 0x344) & 2) {
                        var_r4_3 = var_r30 >> 0x17U;
                        if (var_r31 > 0x17) {
                            var_r4_3 |= var_r29 >> (0x37 - var_r31);
                        }
                        temp_r3_5 = M2C_FIELD(lbl_8036C13C + (var_r4_3 * 2), M2C_UNK *, 0);
                        var_r31 += (u8) temp_r3_5;
                        M2C_FIELD(arg0, s32 *, 0x348) = (s32) ((temp_r3_5 << 0x10) & 0xFFF00000);
                        if (var_r31 >= 0x20) {
                            var_r31 -= 0x20;
                            var_r30 = var_r29 << var_r31;
                            var_r29 = *var_r28;
                            var_r28 += 4;
                        } else {
                            var_r30 <<= (u8) temp_r3_5;
                        }
                    } else {
                        M2C_FIELD(arg0, s32 *, 0x348) = 0;
                    }
                    M2C_FIELD(arg0, u32 *, 0) = var_r30;
                    M2C_FIELD(arg0, u32 *, 4) = var_r29;
                    M2C_FIELD(arg0, s32 *, 8) = var_r31;
                    M2C_FIELD(arg0, u32 **, 0xC) = var_r28;
                    temp_r3_6 = M2C_FIELD(arg0, u32 *, 0x344);
                    if (temp_r3_6 & 1) {
                        M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x2C8)(arg0);
                        M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x2D0)(arg0);
                        M2C_FIELD(arg0, s32 *, 0x2FC) = 0;
                        M2C_FIELD(arg0, s32 *, 0x300) = 0;
                        M2C_FIELD(arg0, s32 *, 0x304) = 0;
                        M2C_FIELD(arg0, s32 *, 0x308) = 0;
                        M2C_FIELD(arg0, s32 *, 0x320) = 0;
                        M2C_FIELD(arg0, s32 *, 0x324) = 0;
                        M2C_FIELD(arg0, s32 *, 0x328) = 0;
                        M2C_FIELD(arg0, s32 *, 0x32C) = 0;
                    } else {
                        M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x2D4) = (M2C_UNK (*)(u32)) M2C_FIELD(arg0 + ((temp_r3_6 & 0xC) + 0x2D4), M2C_UNK *, 0);
                        if ((s32) M2C_FIELD(arg0, s32 *, 0x348) != 0) {
                            M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x2CC)(arg0);
                        }
                        M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x2D4)(arg0);
                        M2C_FIELD(arg0, s32 *, 0x34C) = 0x400;
                        M2C_FIELD(arg0, s32 *, 0x354) = 0x400;
                        M2C_FIELD(arg0, s32 *, 0x350) = 0x400;
                    }
                    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x1324) - 1;
                    M2C_FIELD(arg0, s32 *, 0x1324) = temp_r0_3;
                    if (temp_r0_3 <= 0) {
                        M2C_FIELD(arg0, s32 *, 0x1324) = (s32) M2C_FIELD(arg0, s32 *, 0x1AC);
                        M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x1B0)(M2C_FIELD(arg0, s32 *, 0x1B4));
                    }
                    var_r31 = M2C_FIELD(arg0, s32 *, 8);
                    var_r28 = M2C_FIELD(arg0, u32 **, 0xC);
                    temp_r27_3 = var_r31 & 7;
                    var_r30 = M2C_FIELD(arg0, u32 *, 0);
                    var_r29 = M2C_FIELD(arg0, u32 *, 4);
                    temp_r4_2 = (int) (((var_r28 + ((s32) ((var_r31 - temp_r27_3) + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308));
                    if ((s32) (M2C_FIELD(arg0, s32 *, 0x130C) - temp_r4_2) <= 0x800) {
                        temp_r3_7 = (void *) (arg0 + 0x1308);
                        fn_801AA83C(temp_r3_7, temp_r4_2, temp_r3_7, &sp10);
                        temp_r6_3 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                        M2C_FIELD(temp_r6_3, M2C_UNK (**)(u32, M2C_UNK, s32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6_3);
                        temp_r6_4 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
                        M2C_FIELD(temp_r6_4, u64 (**)(u32, M2C_UNK, M2C_UNK *, void *), 0x1C)(arg1, 1, &sp10, temp_r6_4);
                        M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
                        temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x1308);
                        temp_r28_2 = temp_r0_4 & 0xFFFFFFFC;
                        temp_r31_2 = (temp_r0_4 - temp_r28_2) * 8;
                        var_r29 = M2C_FIELD(temp_r28_2, u32 *, 4);
                        var_r28 = (unsigned int *) (temp_r28_2 + 8);
                        var_r31 = temp_r31_2 + temp_r27_3;
                        if (var_r31 >= 0x20) {
                            var_r31 -= 0x20;
                            var_r30 = var_r29 << var_r31;
                            var_r29 = M2C_FIELD(temp_r28_2, u32 *, 8);
                            var_r28 += 4;
                        } else {
                            var_r30 = (M2C_FIELD(temp_r28_2, s32 *, 0) << temp_r31_2) << temp_r27_3;
                        }
                    }
                    var_r27 = 0;
                    goto loop_3;
                }
            }
        }
    }
    temp_r3_8 = (void *) (arg0 + 0x1308);
    fn_801AA83C(temp_r3_8, ((var_r28 + ((s32) (var_r31 + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308), temp_r3_8, &sp8);
    temp_r6_5 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_5, M2C_UNK (**)(u32, M2C_UNK, s32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6_5);
    temp_r6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    return fn_801B5A58(arg1, (u32) M2C_FIELD(temp_r6, u64 (**)(u32, M2C_UNK, M2C_UNK *, void *), 0x1C)(arg1, 1, &sp8, temp_r6), ((s32)0));
}
