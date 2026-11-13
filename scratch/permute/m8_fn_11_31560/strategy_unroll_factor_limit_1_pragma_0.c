#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 *lbl_80386450;

void fn_11_31560(void) {
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    s32 *temp_r4;
    s32 *temp_r4_2;
    s32 *temp_r4_4;
    s32 *temp_r4_5;
    s32 *temp_r5_7;
    s32 *temp_r5_8;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_ctr_3;
    s32 temp_ctr_4;
    s32 temp_ctr_5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r3_5;
    s32 temp_r6;
    s32 temp_r6_2;
    u8 temp_r3_4;
    void *temp_r3;
    void *temp_r4_3;
    u8 *temp_r5;
    void *temp_r5_10;
    void *temp_r5_11;
    void *temp_r5_12;
    void *temp_r5_13;
    void *temp_r5_14;
    void *temp_r5_15;
    void *temp_r5_16;
    void *temp_r5_17;
    void *temp_r5_18;
    void *temp_r5_19;
    void *temp_r5_20;
    void *temp_r5_21;
    void *temp_r5_22;
    void *temp_r5_23;
    void *temp_r5_24;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_6;
    void *temp_r5_9;
    u8 *temp_r6_3;
    u8 *temp_r6_4;
    u8 *temp_r6_5;
    u8 *temp_r6_6;
    u8 *temp_r6_7;
    u8 *temp_r6_8;
    void *phi_r7;
    s32 *phi_r4;
    s32 *phi_r3;
    s32 phi_ctr;
    s32 *phi_r4_2;
    s32 *phi_r3_2;
    s32 phi_ctr_2;
    s32 phi_r8;
    s32 *phi_r6;
    void *phi_r7_2;
    s32 *phi_r5;
    s32 *phi_r4_3;
    s32 phi_ctr_3;
    s32 *phi_r5_2;
    s32 *phi_r4_4;
    s32 phi_ctr_4;
    s32 phi_r8_2;
    s32 *phi_r6_2;
    s32 phi_r4_5;
    s32 phi_ctr_5;
    void *phi_r5_3;
    s32 phi_r6_3;
    void *phi_r6_4;
    s32 phi_r3_3;

    if ((void *) lbl_80386450 != NULL) {
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == 0U) {
            phi_r5_3 = lbl_80386450;
        } else {
            temp_r5 = lbl_80386450 + 0x18;
            phi_r5_3 = temp_r5;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == 0U) {

            } else {
                temp_r5_2 = temp_r5 + 0x18;
                phi_r5_3 = temp_r5_2;
                if ((u32) M2C_FIELD(temp_r5, u32 *, 0x18) == 0U) {

                } else {
                    temp_r5_3 = temp_r5_2 + 0x18;
                    phi_r5_3 = temp_r5_3;
                    if ((u32) M2C_FIELD(temp_r5_2, u32 *, 0x18) == 0U) {

                    } else {
                        temp_r5_4 = temp_r5_3 + 0x18;
                        phi_r5_3 = temp_r5_4;
                        if ((u32) M2C_FIELD(temp_r5_3, u32 *, 0x18) == 0U) {

                        } else {
                            temp_r5_5 = temp_r5_4 + 0x18;
                            phi_r5_3 = temp_r5_5;
                            if ((u32) M2C_FIELD(temp_r5_4, u32 *, 0x18) == 0U) {

                            } else {
                                temp_r5_6 = temp_r5_5 + 0x18;
                                phi_r5_3 = temp_r5_6;
                                if ((u32) M2C_FIELD(temp_r5_5, u32 *, 0x18) == 0U) {

                                } else {
                                    phi_r5_3 = temp_r5_6 + 0x18;
                                    if ((u32) M2C_FIELD(temp_r5_6, u32 *, 0x18) == 0U) {

                                    } else {
                                        phi_r5_3 = NULL;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        phi_r7 = NULL;
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == 0U) {
            phi_r7 = M2C_FIELD(lbl_80386450, void **, 4);
        } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == 0U) {
            phi_r7 = M2C_FIELD(lbl_80386450, void **, 0x1C);
        } else {
            temp_r3 = lbl_80386450 + 0x30;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == 0U) {
                phi_r7 = M2C_FIELD(temp_r3, void **, 4);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x18) == 0U) {
                phi_r7 = M2C_FIELD(temp_r3, void **, 0x1C);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x30) == 0U) {
                phi_r7 = M2C_FIELD(temp_r3, void **, 0x34);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x48) == 0U) {
                phi_r7 = M2C_FIELD(temp_r3, void **, 0x4C);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x60) == 0U) {
                phi_r7 = M2C_FIELD(temp_r3, void **, 0x64);
            } else if ((u32) M2C_FIELD(temp_r3, u32 *, 0x78) == 0U) {
                phi_r7 = M2C_FIELD(temp_r3, void **, 0x7C);
            }
        }
        if (phi_r7 != NULL) {
            temp_r3_2 = M2C_FIELD(phi_r5_3, s32 **, 8);
            temp_r0 = M2C_FIELD(phi_r7, s32 *, 4) * 0xC;
            temp_r4 = M2C_FIELD(phi_r5_3, s32 **, 0xC);
            temp_r6 = temp_r0 / 4;
            phi_r4 = temp_r4;
            phi_r3 = temp_r3_2;
            phi_r4_2 = temp_r4;
            phi_r3_2 = temp_r3_2;
            phi_r6_3 = temp_r6;
            if ((temp_r6 > 0) != 0) {
                temp_r0_2 = temp_r0 / 32;
                phi_ctr = temp_r0_2;
                if (temp_r0_2 != 0) {
                    do {
                        M2C_FIELD(phi_r3, s32 *, 0) = M2C_FIELD(phi_r4, s32 *, 0);
                        M2C_FIELD(phi_r3, s32 *, 4) = (s32) M2C_FIELD(phi_r4, s32 *, 4);
                        M2C_FIELD(phi_r3, s32 *, 8) = (s32) M2C_FIELD(phi_r4, s32 *, 8);
                        M2C_FIELD(phi_r3, s32 *, 0xC) = (s32) M2C_FIELD(phi_r4, s32 *, 0xC);
                        M2C_FIELD(phi_r3, s32 *, 0x10) = (s32) M2C_FIELD(phi_r4, s32 *, 0x10);
                        M2C_FIELD(phi_r3, s32 *, 0x14) = (s32) M2C_FIELD(phi_r4, s32 *, 0x14);
                        M2C_FIELD(phi_r3, s32 *, 0x18) = (s32) M2C_FIELD(phi_r4, s32 *, 0x18);
                        temp_r4_2 = phi_r4 + 0x20;
                        M2C_FIELD(phi_r3, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r4, s32 *, 0x1C);
                        temp_r3_3 = phi_r3 + 0x20;
                        temp_ctr = phi_ctr - 1;
                        phi_r4 = temp_r4_2;
                        phi_r3 = temp_r3_3;
                        phi_ctr = temp_ctr;
                        phi_r4_2 = temp_r4_2;
                        phi_r3_2 = temp_r3_3;
                    } while (temp_ctr != 0);
                    temp_r6_2 = temp_r6 & 7;
                    phi_r6_3 = temp_r6_2;
                    if (temp_r6_2 != 0) {
                        goto block_39;
                    }
                } else {
block_39:
                    phi_ctr_2 = phi_r6_3;
                    do {
                        *phi_r3_2 = *phi_r4_2;
                        temp_ctr_2 = phi_ctr_2 - 1;
                        phi_r4_2 += 4;
                        phi_r3_2 += 4;
                        phi_ctr_2 = temp_ctr_2;
                    } while (temp_ctr_2 != 0);
                }
            }
            phi_r8 = 0;
            phi_r6 = M2C_FIELD(phi_r5_3, s32 **, 8);
loop_43:
            if (phi_r8 < (s32) M2C_FIELD(phi_r7, s32 *, 4)) {
                M2C_FIELD(phi_r6, s16 *, 2) = (s16) ((s8) M2C_FIELD(phi_r6, u8 *, 9) + ((s8) M2C_FIELD(phi_r6, u8 *, 8) + M2C_FIELD(phi_r6, s16 *, 2)));
                M2C_FIELD(phi_r6, u8 *, 9) = 0U;
                M2C_FIELD(phi_r6, u8 *, 8) = 0U;
                M2C_FIELD(phi_r6, s16 *, 0) = 0;
                M2C_FIELD(phi_r6, s8 *, 0xA) = 0;
                M2C_FIELD(phi_r6, u8 *, 4) = (u8) (M2C_FIELD(phi_r6, u8 *, 4) & 0xFFFFFFFB);
                M2C_FIELD(phi_r6, s8 *, 6) = 0;
                phi_r8 += 1;
                phi_r6 += 0xC;
                goto loop_43;
            }
        }
        temp_r3_4 = M2C_FIELD(lbl_80386450, u8 *, 0xC4);
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == temp_r3_4) {
            phi_r6_4 = lbl_80386450;
        } else {
            temp_r6_3 = lbl_80386450 + 0x18;
            phi_r6_4 = temp_r6_3;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == temp_r3_4) {

            } else {
                temp_r6_4 = temp_r6_3 + 0x18;
                phi_r6_4 = temp_r6_4;
                if ((u32) M2C_FIELD(temp_r6_3, u32 *, 0x18) == temp_r3_4) {

                } else {
                    temp_r6_5 = temp_r6_4 + 0x18;
                    phi_r6_4 = temp_r6_5;
                    if ((u32) M2C_FIELD(temp_r6_4, u32 *, 0x18) == temp_r3_4) {

                    } else {
                        temp_r6_6 = temp_r6_5 + 0x18;
                        phi_r6_4 = temp_r6_6;
                        if ((u32) M2C_FIELD(temp_r6_5, u32 *, 0x18) == temp_r3_4) {

                        } else {
                            temp_r6_7 = temp_r6_6 + 0x18;
                            phi_r6_4 = temp_r6_7;
                            if ((u32) M2C_FIELD(temp_r6_6, u32 *, 0x18) == temp_r3_4) {

                            } else {
                                temp_r6_8 = temp_r6_7 + 0x18;
                                phi_r6_4 = temp_r6_8;
                                if ((u32) M2C_FIELD(temp_r6_7, u32 *, 0x18) == temp_r3_4) {

                                } else {
                                    phi_r6_4 = temp_r6_8 + 0x18;
                                    if ((u32) M2C_FIELD(temp_r6_8, u32 *, 0x18) == temp_r3_4) {

                                    } else {
                                        phi_r6_4 = NULL;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        phi_r7_2 = NULL;
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == temp_r3_4) {
            phi_r7_2 = M2C_FIELD(lbl_80386450, void **, 4);
        } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == temp_r3_4) {
            phi_r7_2 = M2C_FIELD(lbl_80386450, void **, 0x1C);
        } else {
            temp_r4_3 = lbl_80386450 + 0x30;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == temp_r3_4) {
                phi_r7_2 = M2C_FIELD(temp_r4_3, void **, 4);
            } else if ((u32) M2C_FIELD(temp_r4_3, u32 *, 0x18) == temp_r3_4) {
                phi_r7_2 = M2C_FIELD(temp_r4_3, void **, 0x1C);
            } else if ((u32) M2C_FIELD(temp_r4_3, u32 *, 0x30) == temp_r3_4) {
                phi_r7_2 = M2C_FIELD(temp_r4_3, void **, 0x34);
            } else if ((u32) M2C_FIELD(temp_r4_3, u32 *, 0x48) == temp_r3_4) {
                phi_r7_2 = M2C_FIELD(temp_r4_3, void **, 0x4C);
            } else if ((u32) M2C_FIELD(temp_r4_3, u32 *, 0x60) == temp_r3_4) {
                phi_r7_2 = M2C_FIELD(temp_r4_3, void **, 0x64);
            } else if ((u32) M2C_FIELD(temp_r4_3, u32 *, 0x78) == temp_r3_4) {
                phi_r7_2 = M2C_FIELD(temp_r4_3, void **, 0x7C);
            }
        }
        if (phi_r7_2 != NULL) {
            temp_r4_4 = M2C_FIELD(phi_r6_4, s32 **, 8);
            temp_r0_3 = M2C_FIELD(phi_r7_2, s32 *, 4) * 0xC;
            temp_r5_7 = M2C_FIELD(phi_r6_4, s32 **, 0xC);
            temp_r0_4 = temp_r0_3 / 4;
            phi_r5 = temp_r5_7;
            phi_r4_3 = temp_r4_4;
            phi_r5_2 = temp_r5_7;
            phi_r4_4 = temp_r4_4;
            phi_r3_3 = temp_r0_4;
            if ((temp_r0_4 > 0) != 0) {
                temp_r0_5 = temp_r0_3 / 32;
                phi_ctr_3 = temp_r0_5;
                if (temp_r0_5 != 0) {
                    do {
                        M2C_FIELD(phi_r4_3, s32 *, 0) = M2C_FIELD(phi_r5, s32 *, 0);
                        M2C_FIELD(phi_r4_3, s32 *, 4) = (s32) M2C_FIELD(phi_r5, s32 *, 4);
                        M2C_FIELD(phi_r4_3, s32 *, 8) = (s32) M2C_FIELD(phi_r5, s32 *, 8);
                        M2C_FIELD(phi_r4_3, s32 *, 0xC) = (s32) M2C_FIELD(phi_r5, s32 *, 0xC);
                        M2C_FIELD(phi_r4_3, s32 *, 0x10) = (s32) M2C_FIELD(phi_r5, s32 *, 0x10);
                        M2C_FIELD(phi_r4_3, s32 *, 0x14) = (s32) M2C_FIELD(phi_r5, s32 *, 0x14);
                        M2C_FIELD(phi_r4_3, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5, s32 *, 0x18);
                        temp_r5_8 = phi_r5 + 0x20;
                        M2C_FIELD(phi_r4_3, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r5, s32 *, 0x1C);
                        temp_r4_5 = phi_r4_3 + 0x20;
                        temp_ctr_3 = phi_ctr_3 - 1;
                        phi_r5 = temp_r5_8;
                        phi_r4_3 = temp_r4_5;
                        phi_ctr_3 = temp_ctr_3;
                        phi_r5_2 = temp_r5_8;
                        phi_r4_4 = temp_r4_5;
                    } while (temp_ctr_3 != 0);
                    temp_r3_5 = temp_r0_4 & 7;
                    phi_r3_3 = temp_r3_5;
                    if (temp_r3_5 != 0) {
                        goto block_82;
                    }
                } else {
block_82:
                    phi_ctr_4 = phi_r3_3;
                    do {
                        *phi_r4_4 = *phi_r5_2;
                        temp_ctr_4 = phi_ctr_4 - 1;
                        phi_r5_2 += 4;
                        phi_r4_4 += 4;
                        phi_ctr_4 = temp_ctr_4;
                    } while (temp_ctr_4 != 0);
                }
            }
            phi_r8_2 = 0;
            phi_r6_2 = M2C_FIELD(phi_r6_4, s32 **, 8);
loop_86:
            if (phi_r8_2 < (s32) M2C_FIELD(phi_r7_2, s32 *, 4)) {
                M2C_FIELD(phi_r6_2, s16 *, 2) = (s16) ((s8) M2C_FIELD(phi_r6_2, u8 *, 9) + ((s8) M2C_FIELD(phi_r6_2, u8 *, 8) + M2C_FIELD(phi_r6_2, s16 *, 2)));
                M2C_FIELD(phi_r6_2, u8 *, 9) = 0U;
                M2C_FIELD(phi_r6_2, u8 *, 8) = 0U;
                M2C_FIELD(phi_r6_2, s16 *, 0) = 0;
                M2C_FIELD(phi_r6_2, s8 *, 0xA) = 0;
                M2C_FIELD(phi_r6_2, u8 *, 4) = (u8) (M2C_FIELD(phi_r6_2, u8 *, 4) & 0xFFFFFFFB);
                M2C_FIELD(phi_r6_2, s8 *, 6) = 0;
                phi_r8_2 += 1;
                phi_r6_2 += 0xC;
                goto loop_86;
            }
        }
        phi_r4_5 = 0;
        phi_ctr_5 = 0x24;
        do {
            temp_r5_9 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_9, u8 *, 0x250) = (u8) M2C_FIELD(temp_r5_9, u8 *, 0x498);
            temp_r5_10 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_10, u8 *, 0x370) = (u8) M2C_FIELD(temp_r5_10, u8 *, 0x5B8);
            temp_r5_11 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_11, u8 *, 0x251) = (u8) M2C_FIELD(temp_r5_11, u8 *, 0x499);
            temp_r5_12 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_12, u8 *, 0x371) = (u8) M2C_FIELD(temp_r5_12, u8 *, 0x5B9);
            temp_r5_13 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_13, u8 *, 0x252) = (u8) M2C_FIELD(temp_r5_13, u8 *, 0x49A);
            temp_r5_14 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_14, u8 *, 0x372) = (u8) M2C_FIELD(temp_r5_14, u8 *, 0x5BA);
            temp_r5_15 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_15, u8 *, 0x253) = (u8) M2C_FIELD(temp_r5_15, u8 *, 0x49B);
            temp_r5_16 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_16, u8 *, 0x373) = (u8) M2C_FIELD(temp_r5_16, u8 *, 0x5BB);
            temp_r5_17 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_17, u8 *, 0x254) = (u8) M2C_FIELD(temp_r5_17, u8 *, 0x49C);
            temp_r5_18 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_18, u8 *, 0x374) = (u8) M2C_FIELD(temp_r5_18, u8 *, 0x5BC);
            temp_r5_19 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_19, u8 *, 0x255) = (u8) M2C_FIELD(temp_r5_19, u8 *, 0x49D);
            temp_r5_20 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_20, u8 *, 0x375) = (u8) M2C_FIELD(temp_r5_20, u8 *, 0x5BD);
            temp_r5_21 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_21, u8 *, 0x256) = (u8) M2C_FIELD(temp_r5_21, u8 *, 0x49E);
            temp_r5_22 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_22, u8 *, 0x376) = (u8) M2C_FIELD(temp_r5_22, u8 *, 0x5BE);
            temp_r5_23 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_23, u8 *, 0x257) = (u8) M2C_FIELD(temp_r5_23, u8 *, 0x49F);
            temp_r5_24 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_24, u8 *, 0x377) = (u8) M2C_FIELD(temp_r5_24, u8 *, 0x5BF);
            temp_ctr_5 = phi_ctr_5 - 1;
            phi_r4_5 += 8;
            phi_ctr_5 = temp_ctr_5;
        } while (temp_ctr_5 != 0);
        M2C_FIELD(lbl_80386450, s32 *, 0x490) = (s32) M2C_FIELD(lbl_80386450, s32 *, 0x6D8);
    }
}
