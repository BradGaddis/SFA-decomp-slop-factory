#include "types.h"

extern u8 *lbl_80386450;

void fn_11_31560(void) {
    s32 *var_r3;
    s32 *var_r4;
    s32 *var_r4_2;
    s32 *var_r5_2;
    s32 *var_r6_2;
    s32 *var_r6_4;
    s32 temp_r0_10;
    s32 temp_r0_17;
    s32 temp_r0_18;
    s32 temp_r0_19;
    s32 temp_r0_20;
    s32 temp_r0_21;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_r3_2;
    s32 var_r4_3;
    s32 var_r6;
    s32 var_r8;
    s32 var_r8_2;
    u32 temp_r0;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_14;
    u32 temp_r0_15;
    u32 temp_r0_16;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u8 temp_r3_2;
    void *temp_r3;
    void *temp_r4;
    void *temp_r5;
    void *temp_r5_10;
    void *temp_r5_11;
    void *temp_r5_12;
    void *temp_r5_13;
    void *temp_r5_14;
    void *temp_r5_15;
    void *temp_r5_16;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    void *temp_r5_5;
    void *temp_r5_6;
    void *temp_r5_7;
    void *temp_r5_8;
    void *temp_r5_9;
    u8 *var_r5;
    u8 *var_r6_3;
    void *var_r7;
    void *var_r7_2;

    if ((void *) lbl_80386450 != NULL) {
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == 0U) {
            var_r5 = lbl_80386450;
        } else {
            var_r5 = lbl_80386450 + 0x18;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == 0U) {

            } else {
                temp_r0 = M2C_FIELD(var_r5, u32 *, 0x18);
                var_r5 += 0x18;
                if (temp_r0 == 0U) {

                } else {
                    temp_r0_2 = M2C_FIELD(var_r5, u32 *, 0x18);
                    var_r5 += 0x18;
                    if (temp_r0_2 == 0U) {

                    } else {
                        temp_r0_3 = M2C_FIELD(var_r5, u32 *, 0x18);
                        var_r5 += 0x18;
                        if (temp_r0_3 == 0U) {

                        } else {
                            temp_r0_4 = M2C_FIELD(var_r5, u32 *, 0x18);
                            var_r5 += 0x18;
                            if (temp_r0_4 == 0U) {

                            } else {
                                temp_r0_5 = M2C_FIELD(var_r5, u32 *, 0x18);
                                var_r5 += 0x18;
                                if (temp_r0_5 == 0U) {

                                } else {
                                    temp_r0_6 = M2C_FIELD(var_r5, u32 *, 0x18);
                                    var_r5 += 0x18;
                                    if (temp_r0_6 == 0U) {

                                    } else {
                                        var_r5 = NULL;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        var_r7 = NULL;
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == 0U) {
            var_r7 = M2C_FIELD(lbl_80386450, void **, 4);
        } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == 0U) {
            var_r7 = M2C_FIELD(lbl_80386450, void **, 0x1C);
        } else {
            temp_r3 = lbl_80386450 + 0x30;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == 0U) {
                var_r7 = M2C_FIELD(temp_r3, void **, 4);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x18) == 0U) {
                var_r7 = M2C_FIELD(temp_r3, void **, 0x1C);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x30) == 0U) {
                var_r7 = M2C_FIELD(temp_r3, void **, 0x34);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x48) == 0U) {
                var_r7 = M2C_FIELD(temp_r3, void **, 0x4C);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x60) == 0U) {
                var_r7 = M2C_FIELD(temp_r3, void **, 0x64);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x78) == 0U) {
                var_r7 = M2C_FIELD(temp_r3, void **, 0x7C);
            }
        }
        if (var_r7 != NULL) {
            var_r3 = M2C_FIELD(var_r5, s32 **, 8);
            temp_r0_7 = M2C_FIELD(var_r7, s32 *, 4) * 0xC;
            var_r4 = M2C_FIELD(var_r5, s32 **, 0xC);
            var_r6 = temp_r0_7 / 4;
            if (var_r6 > 0) {
                temp_r0_8 = temp_r0_7 / 32;
                var_ctr = temp_r0_8;
                if (temp_r0_8 != 0) {
                    do {
                        M2C_FIELD(var_r3, s32 *, 0) = M2C_FIELD(var_r4, s32 *, 0);
                        M2C_FIELD(var_r3, s32 *, 4) = (s32) M2C_FIELD(var_r4, s32 *, 4);
                        M2C_FIELD(var_r3, s32 *, 8) = (s32) M2C_FIELD(var_r4, s32 *, 8);
                        M2C_FIELD(var_r3, s32 *, 0xC) = (s32) M2C_FIELD(var_r4, s32 *, 0xC);
                        M2C_FIELD(var_r3, s32 *, 0x10) = (s32) M2C_FIELD(var_r4, s32 *, 0x10);
                        M2C_FIELD(var_r3, s32 *, 0x14) = (s32) M2C_FIELD(var_r4, s32 *, 0x14);
                        M2C_FIELD(var_r3, s32 *, 0x18) = (s32) M2C_FIELD(var_r4, s32 *, 0x18);
                        temp_r0_9 = M2C_FIELD(var_r4, s32 *, 0x1C);
                        var_r4 += 0x20;
                        M2C_FIELD(var_r3, s32 *, 0x1C) = temp_r0_9;
                        var_r3 += 0x20;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r6 &= 7;
                    if (var_r6 != 0) {
                        goto block_39;
                    }
                } else {
block_39:
                    var_ctr_2 = var_r6;
                    do {
                        temp_r0_10 = *var_r4;
                        var_r4 += 4;
                        *var_r3 = temp_r0_10;
                        var_r3 += 4;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
            var_r8 = 0;
            var_r6_2 = M2C_FIELD(var_r5, s32 **, 8);
loop_43:
            if (var_r8 < (s32) M2C_FIELD(var_r7, s32 *, 4)) {
                var_r8 += 1;
                M2C_FIELD(var_r6_2, s16 *, 2) = (s16) ((s8) M2C_FIELD(var_r6_2, u8 *, 9) + ((s8) M2C_FIELD(var_r6_2, u8 *, 8) + M2C_FIELD(var_r6_2, s16 *, 2)));
                M2C_FIELD(var_r6_2, u8 *, 9) = 0U;
                M2C_FIELD(var_r6_2, u8 *, 8) = 0U;
                M2C_FIELD(var_r6_2, s16 *, 0) = 0;
                M2C_FIELD(var_r6_2, s8 *, 0xA) = 0;
                M2C_FIELD(var_r6_2, u8 *, 4) = (u8) (M2C_FIELD(var_r6_2, u8 *, 4) & 0xFFFFFFFB);
                M2C_FIELD(var_r6_2, s8 *, 6) = 0;
                var_r6_2 += 0xC;
                goto loop_43;
            }
        }
        temp_r3_2 = M2C_FIELD(lbl_80386450, u8 *, 0xC4);
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == temp_r3_2) {
            var_r6_3 = lbl_80386450;
        } else {
            var_r6_3 = lbl_80386450 + 0x18;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == temp_r3_2) {

            } else {
                temp_r0_11 = M2C_FIELD(var_r6_3, u32 *, 0x18);
                var_r6_3 += 0x18;
                if (temp_r0_11 == temp_r3_2) {

                } else {
                    temp_r0_12 = M2C_FIELD(var_r6_3, u32 *, 0x18);
                    var_r6_3 += 0x18;
                    if (temp_r0_12 == temp_r3_2) {

                    } else {
                        temp_r0_13 = M2C_FIELD(var_r6_3, u32 *, 0x18);
                        var_r6_3 += 0x18;
                        if (temp_r0_13 == temp_r3_2) {

                        } else {
                            temp_r0_14 = M2C_FIELD(var_r6_3, u32 *, 0x18);
                            var_r6_3 += 0x18;
                            if (temp_r0_14 == temp_r3_2) {

                            } else {
                                temp_r0_15 = M2C_FIELD(var_r6_3, u32 *, 0x18);
                                var_r6_3 += 0x18;
                                if (temp_r0_15 == temp_r3_2) {

                                } else {
                                    temp_r0_16 = M2C_FIELD(var_r6_3, u32 *, 0x18);
                                    var_r6_3 += 0x18;
                                    if (temp_r0_16 == temp_r3_2) {

                                    } else {
                                        var_r6_3 = NULL;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        var_r7_2 = NULL;
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == temp_r3_2) {
            var_r7_2 = M2C_FIELD(lbl_80386450, void **, 4);
        } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == temp_r3_2) {
            var_r7_2 = M2C_FIELD(lbl_80386450, void **, 0x1C);
        } else {
            temp_r4 = lbl_80386450 + 0x30;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == temp_r3_2) {
                var_r7_2 = M2C_FIELD(temp_r4, void **, 4);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x18) == temp_r3_2) {
                var_r7_2 = M2C_FIELD(temp_r4, void **, 0x1C);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x30) == temp_r3_2) {
                var_r7_2 = M2C_FIELD(temp_r4, void **, 0x34);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x48) == temp_r3_2) {
                var_r7_2 = M2C_FIELD(temp_r4, void **, 0x4C);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x60) == temp_r3_2) {
                var_r7_2 = M2C_FIELD(temp_r4, void **, 0x64);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x78) == temp_r3_2) {
                var_r7_2 = M2C_FIELD(temp_r4, void **, 0x7C);
            }
        }
        if (var_r7_2 != NULL) {
            var_r4_2 = M2C_FIELD(var_r6_3, s32 **, 8);
            temp_r0_17 = M2C_FIELD(var_r7_2, s32 *, 4) * 0xC;
            var_r5_2 = M2C_FIELD(var_r6_3, s32 **, 0xC);
            temp_r0_18 = temp_r0_17 / 4;
            var_r3_2 = temp_r0_18;
            if (temp_r0_18 > 0) {
                temp_r0_19 = temp_r0_17 / 32;
                var_ctr_3 = temp_r0_19;
                if (temp_r0_19 != 0) {
                    do {
                        M2C_FIELD(var_r4_2, s32 *, 0) = M2C_FIELD(var_r5_2, s32 *, 0);
                        M2C_FIELD(var_r4_2, s32 *, 4) = (s32) M2C_FIELD(var_r5_2, s32 *, 4);
                        M2C_FIELD(var_r4_2, s32 *, 8) = (s32) M2C_FIELD(var_r5_2, s32 *, 8);
                        M2C_FIELD(var_r4_2, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_2, s32 *, 0xC);
                        M2C_FIELD(var_r4_2, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x10);
                        M2C_FIELD(var_r4_2, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x14);
                        M2C_FIELD(var_r4_2, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x18);
                        temp_r0_20 = M2C_FIELD(var_r5_2, s32 *, 0x1C);
                        var_r5_2 += 0x20;
                        M2C_FIELD(var_r4_2, s32 *, 0x1C) = temp_r0_20;
                        var_r4_2 += 0x20;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                    var_r3_2 &= 7;
                    if (var_r3_2 != 0) {
                        goto block_82;
                    }
                } else {
block_82:
                    var_ctr_4 = var_r3_2;
                    do {
                        temp_r0_21 = *var_r5_2;
                        var_r5_2 += 4;
                        *var_r4_2 = temp_r0_21;
                        var_r4_2 += 4;
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                }
            }
            var_r8_2 = 0;
            var_r6_4 = M2C_FIELD(var_r6_3, s32 **, 8);
loop_86:
            if (var_r8_2 < (s32) M2C_FIELD(var_r7_2, s32 *, 4)) {
                var_r8_2 += 1;
                M2C_FIELD(var_r6_4, s16 *, 2) = (s16) ((s8) M2C_FIELD(var_r6_4, u8 *, 9) + ((s8) M2C_FIELD(var_r6_4, u8 *, 8) + M2C_FIELD(var_r6_4, s16 *, 2)));
                M2C_FIELD(var_r6_4, u8 *, 9) = 0U;
                M2C_FIELD(var_r6_4, u8 *, 8) = 0U;
                M2C_FIELD(var_r6_4, s16 *, 0) = 0;
                M2C_FIELD(var_r6_4, s8 *, 0xA) = 0;
                M2C_FIELD(var_r6_4, u8 *, 4) = (u8) (M2C_FIELD(var_r6_4, u8 *, 4) & 0xFFFFFFFB);
                M2C_FIELD(var_r6_4, s8 *, 6) = 0;
                var_r6_4 += 0xC;
                goto loop_86;
            }
        }
        var_r4_3 = 0;
        var_ctr_5 = 0x24;
        do {
            temp_r5 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5, u8 *, 0x250) = (u8) M2C_FIELD(temp_r5, u8 *, 0x498);
            temp_r5_2 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_2, u8 *, 0x370) = (u8) M2C_FIELD(temp_r5_2, u8 *, 0x5B8);
            temp_r5_3 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_3, u8 *, 0x251) = (u8) M2C_FIELD(temp_r5_3, u8 *, 0x499);
            temp_r5_4 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_4, u8 *, 0x371) = (u8) M2C_FIELD(temp_r5_4, u8 *, 0x5B9);
            temp_r5_5 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_5, u8 *, 0x252) = (u8) M2C_FIELD(temp_r5_5, u8 *, 0x49A);
            temp_r5_6 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_6, u8 *, 0x372) = (u8) M2C_FIELD(temp_r5_6, u8 *, 0x5BA);
            temp_r5_7 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_7, u8 *, 0x253) = (u8) M2C_FIELD(temp_r5_7, u8 *, 0x49B);
            temp_r5_8 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_8, u8 *, 0x373) = (u8) M2C_FIELD(temp_r5_8, u8 *, 0x5BB);
            temp_r5_9 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_9, u8 *, 0x254) = (u8) M2C_FIELD(temp_r5_9, u8 *, 0x49C);
            temp_r5_10 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_10, u8 *, 0x374) = (u8) M2C_FIELD(temp_r5_10, u8 *, 0x5BC);
            temp_r5_11 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_11, u8 *, 0x255) = (u8) M2C_FIELD(temp_r5_11, u8 *, 0x49D);
            temp_r5_12 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_12, u8 *, 0x375) = (u8) M2C_FIELD(temp_r5_12, u8 *, 0x5BD);
            temp_r5_13 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_13, u8 *, 0x256) = (u8) M2C_FIELD(temp_r5_13, u8 *, 0x49E);
            temp_r5_14 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_14, u8 *, 0x376) = (u8) M2C_FIELD(temp_r5_14, u8 *, 0x5BE);
            temp_r5_15 = lbl_80386450 + var_r4_3;
            M2C_FIELD(temp_r5_15, u8 *, 0x257) = (u8) M2C_FIELD(temp_r5_15, u8 *, 0x49F);
            temp_r5_16 = lbl_80386450 + var_r4_3;
            var_r4_3 += 8;
            M2C_FIELD(temp_r5_16, u8 *, 0x377) = (u8) M2C_FIELD(temp_r5_16, u8 *, 0x5BF);
            var_ctr_5 -= 1;
        } while (var_ctr_5 != 0);
        M2C_FIELD(lbl_80386450, s32 *, 0x490) = (s32) M2C_FIELD(lbl_80386450, s32 *, 0x6D8);
    }
}
