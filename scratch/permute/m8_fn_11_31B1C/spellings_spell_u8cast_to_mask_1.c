#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 *lbl_80386450;

void fn_11_31B1C(void) {
    s32 *temp_r3_7;
    s32 *temp_r3_8;
    s32 *temp_r4_10;
    s32 *temp_r4_11;
    s32 *temp_r4_2;
    s32 *temp_r4_3;
    s32 *temp_r5_4;
    s32 *temp_r5_5;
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
    s32 temp_r3_10;
    s32 temp_r5;
    s32 temp_r5_2;
    u8 temp_r3_9;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    void *temp_r4;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *temp_r4_8;
    u8 *temp_r4_9;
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
    void *temp_r5_3;
    void *temp_r5_6;
    void *temp_r5_7;
    void *temp_r5_8;
    void *temp_r5_9;
    void *phi_r5;
    s32 *phi_r4;
    s32 *phi_r3;
    s32 phi_ctr;
    s32 *phi_r4_2;
    s32 *phi_r3_2;
    s32 phi_ctr_2;
    void *phi_r6;
    s32 *phi_r5_2;
    s32 *phi_r4_3;
    s32 phi_ctr_3;
    s32 *phi_r5_3;
    s32 *phi_r4_4;
    s32 phi_ctr_4;
    s32 phi_r4_5;
    s32 phi_ctr_5;
    void *phi_r3_3;
    s32 phi_r5_4;
    void *phi_r4_6;
    s32 phi_r3_4;

    if ((void *) lbl_80386450 != NULL) {
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == 0U) {
            phi_r3_3 = lbl_80386450;
        } else {
            temp_r3 = lbl_80386450 + 0x18;
            phi_r3_3 = temp_r3;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == 0U) {

            } else {
                temp_r3_2 = temp_r3 + 0x18;
                phi_r3_3 = temp_r3_2;
                if ((u32) M2C_FIELD(temp_r3, u32 *, 0x18) == 0U) {

                } else {
                    temp_r3_3 = temp_r3_2 + 0x18;
                    phi_r3_3 = temp_r3_3;
                    if ((u32) M2C_FIELD(temp_r3_2, u32 *, 0x18) == 0U) {

                    } else {
                        temp_r3_4 = temp_r3_3 + 0x18;
                        phi_r3_3 = temp_r3_4;
                        if ((u32) M2C_FIELD(temp_r3_3, u32 *, 0x18) == 0U) {

                        } else {
                            temp_r3_5 = temp_r3_4 + 0x18;
                            phi_r3_3 = temp_r3_5;
                            if ((u32) M2C_FIELD(temp_r3_4, u32 *, 0x18) == 0U) {

                            } else {
                                temp_r3_6 = temp_r3_5 + 0x18;
                                phi_r3_3 = temp_r3_6;
                                if ((u32) M2C_FIELD(temp_r3_5, u32 *, 0x18) == 0U) {

                                } else {
                                    phi_r3_3 = temp_r3_6 + 0x18;
                                    if ((u32) M2C_FIELD(temp_r3_6, u32 *, 0x18) == 0U) {

                                    } else {
                                        phi_r3_3 = NULL;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        phi_r5 = NULL;
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == 0U) {
            phi_r5 = M2C_FIELD(lbl_80386450, void **, 4);
        } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == 0U) {
            phi_r5 = M2C_FIELD(lbl_80386450, void **, 0x1C);
        } else {
            temp_r4 = lbl_80386450 + 0x30;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == 0U) {
                phi_r5 = M2C_FIELD(temp_r4, void **, 4);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x18) == 0U) {
                phi_r5 = M2C_FIELD(temp_r4, void **, 0x1C);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x30) == 0U) {
                phi_r5 = M2C_FIELD(temp_r4, void **, 0x34);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x48) == 0U) {
                phi_r5 = M2C_FIELD(temp_r4, void **, 0x4C);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x60) == 0U) {
                phi_r5 = M2C_FIELD(temp_r4, void **, 0x64);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x78) == 0U) {
                phi_r5 = M2C_FIELD(temp_r4, void **, 0x7C);
            }
        }
        if (phi_r5 != NULL) {
            temp_r4_2 = M2C_FIELD(phi_r3_3, s32 **, 8);
            temp_r0 = M2C_FIELD(phi_r5, s32 *, 4) * 0xC;
            temp_r3_7 = M2C_FIELD(phi_r3_3, s32 **, 0xC);
            temp_r5 = temp_r0 / 4;
            phi_r4 = temp_r4_2;
            phi_r3 = temp_r3_7;
            phi_r4_2 = temp_r4_2;
            phi_r3_2 = temp_r3_7;
            phi_r5_4 = temp_r5;
            if (temp_r5 > 0) {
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
                        temp_r4_3 = phi_r4 + 0x20;
                        M2C_FIELD(phi_r3, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r4, s32 *, 0x1C);
                        temp_r3_8 = phi_r3 + 0x20;
                        temp_ctr = phi_ctr - 1;
                        phi_r4 = temp_r4_3;
                        phi_r3 = temp_r3_8;
                        phi_ctr = temp_ctr;
                        phi_r4_2 = temp_r4_3;
                        phi_r3_2 = temp_r3_8;
                    } while (temp_ctr != 0);
                    temp_r5_2 = temp_r5 & 7;
                    phi_r5_4 = temp_r5_2;
                    if (temp_r5_2 != 0) {
                        goto block_39;
                    }
                } else {
block_39:
                    phi_ctr_2 = phi_r5_4;
                    do {
                        *phi_r3_2 = *phi_r4_2;
                        temp_ctr_2 = phi_ctr_2 - 1;
                        phi_r4_2 += 4;
                        phi_r3_2 += 4;
                        phi_ctr_2 = temp_ctr_2;
                    } while (temp_ctr_2 != 0);
                }
            }
        }
        temp_r3_9 = M2C_FIELD(lbl_80386450, u8 *, 0xC4);
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == temp_r3_9) {
            phi_r4_6 = lbl_80386450;
        } else {
  phi_r4_6 = temp_r4_4;
   temp_r4_4 = lbl_80386450 + 0x18;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == temp_r3_9) {

            } else {
                temp_r4_5 = temp_r4_4 + 0x18;
                phi_r4_6 = temp_r4_5;
                if ((u32) M2C_FIELD(temp_r4_4, u32 *, 0x18) == temp_r3_9) {

                } else {
                    temp_r4_6 = temp_r4_5 + 0x18;
                    phi_r4_6 = temp_r4_6;
                    if ((u32) M2C_FIELD(temp_r4_5, u32 *, 0x18) == temp_r3_9) {

                    } else {
                        temp_r4_7 = temp_r4_6 + 0x18;
                        phi_r4_6 = temp_r4_7;
                        if ((u32) M2C_FIELD(temp_r4_6, u32 *, 0x18) == temp_r3_9) {

                        } else {
                            temp_r4_8 = temp_r4_7 + 0x18;
                            phi_r4_6 = temp_r4_8;
                            if ((u32) M2C_FIELD(temp_r4_7, u32 *, 0x18) == temp_r3_9) {

                            } else {
                                temp_r4_9 = temp_r4_8 + 0x18;
                                phi_r4_6 = temp_r4_9;
                                if ((u32) M2C_FIELD(temp_r4_8, u32 *, 0x18) == temp_r3_9) {

                                } else {
                                    phi_r4_6 = temp_r4_9 + 0x18;
                                    if ((u32) M2C_FIELD(temp_r4_9, u32 *, 0x18) == temp_r3_9) {

                                    } else {
                                        phi_r4_6 = NULL;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        phi_r6 = NULL;
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == temp_r3_9) {
            phi_r6 = M2C_FIELD(lbl_80386450, void **, 4);
        } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == temp_r3_9) {
            phi_r6 = M2C_FIELD(lbl_80386450, void **, 0x1C);
        } else {
            temp_r5_3 = lbl_80386450 + 0x30;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == temp_r3_9) {
                phi_r6 = M2C_FIELD(temp_r5_3, void **, 4);
            } else if ((u32) M2C_FIELD(temp_r5_3, u32 *, 0x18) == temp_r3_9) {
                phi_r6 = M2C_FIELD(temp_r5_3, void **, 0x1C);
            } else if ((u32) M2C_FIELD(temp_r5_3, u32 *, 0x30) == temp_r3_9) {
                phi_r6 = M2C_FIELD(temp_r5_3, void **, 0x34);
            } else if ((u32) M2C_FIELD(temp_r5_3, u32 *, 0x48) == temp_r3_9) {
                phi_r6 = M2C_FIELD(temp_r5_3, void **, 0x4C);
            } else if ((u32) M2C_FIELD(temp_r5_3, u32 *, 0x60) == temp_r3_9) {
                phi_r6 = M2C_FIELD(temp_r5_3, void **, 0x64);
            } else if ((u32) M2C_FIELD(temp_r5_3, u32 *, 0x78) == temp_r3_9) {
                phi_r6 = M2C_FIELD(temp_r5_3, void **, 0x7C);
            }
        }
        if (phi_r6 != NULL) {
            temp_r5_4 = M2C_FIELD(phi_r4_6, s32 **, 8);
            temp_r0_3 = M2C_FIELD(phi_r6, s32 *, 4) * 0xC;
            temp_r4_10 = M2C_FIELD(phi_r4_6, s32 **, 0xC);
            temp_r0_4 = temp_r0_3 / 4;
            phi_r5_2 = temp_r5_4;
            phi_r4_3 = temp_r4_10;
            phi_r5_3 = temp_r5_4;
            phi_r4_4 = temp_r4_10;
            phi_r3_4 = temp_r0_4;
            if (temp_r0_4 > 0) {
                temp_r0_5 = temp_r0_3 / 32;
                phi_ctr_3 = temp_r0_5;
                if (temp_r0_5 != 0) {
                    do {
                        M2C_FIELD(phi_r4_3, s32 *, 0) = M2C_FIELD(phi_r5_2, s32 *, 0);
                        M2C_FIELD(phi_r4_3, s32 *, 4) = (s32) M2C_FIELD(phi_r5_2, s32 *, 4);
                        M2C_FIELD(phi_r4_3, s32 *, 8) = (s32) M2C_FIELD(phi_r5_2, s32 *, 8);
                        M2C_FIELD(phi_r4_3, s32 *, 0xC) = (s32) M2C_FIELD(phi_r5_2, s32 *, 0xC);
                        M2C_FIELD(phi_r4_3, s32 *, 0x10) = (s32) M2C_FIELD(phi_r5_2, s32 *, 0x10);
                        M2C_FIELD(phi_r4_3, s32 *, 0x14) = (s32) M2C_FIELD(phi_r5_2, s32 *, 0x14);
                        M2C_FIELD(phi_r4_3, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_2, s32 *, 0x18);
                        temp_r5_5 = phi_r5_2 + 0x20;
                        M2C_FIELD(phi_r4_3, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r5_2, s32 *, 0x1C);
                        temp_r4_11 = phi_r4_3 + 0x20;
                        temp_ctr_3 = phi_ctr_3 - 1;
                        phi_r5_2 = temp_r5_5;
                        phi_r4_3 = temp_r4_11;
                        phi_ctr_3 = temp_ctr_3;
                        phi_r5_3 = temp_r5_5;
                        phi_r4_4 = temp_r4_11;
                    } while (temp_ctr_3 != 0);
                    temp_r3_10 = temp_r0_4 & 7;
                    phi_r3_4 = temp_r3_10;
                    if (temp_r3_10 != 0) {
                        goto block_79;
                    }
                } else {
block_79:
                    phi_ctr_4 = phi_r3_4;
                    do {
                        *phi_r4_4 = *phi_r5_3;
                        temp_ctr_4 = phi_ctr_4 - 1;
                        phi_r5_3 += 4;
                        phi_r4_4 += 4;
                        phi_ctr_4 = temp_ctr_4;
                    } while (temp_ctr_4 != 0);
                }
            }
        }
        phi_r4_5 = 0;
        phi_ctr_5 = 0x24;
        do {
            temp_r5_6 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_6, u8 *, 0x498) = (u8) M2C_FIELD(temp_r5_6, u8 *, 0x250);
            temp_r5_7 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_7, u8 *, 0x5B8) = (M2C_FIELD & 0xFF)(temp_r5_7, u8 *, 0x370);
            temp_r5_8 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_8, u8 *, 0x499) = (u8) M2C_FIELD(temp_r5_8, u8 *, 0x251);
            temp_r5_9 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_9, u8 *, 0x5B9) = (u8) M2C_FIELD(temp_r5_9, u8 *, 0x371);
            temp_r5_10 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_10, u8 *, 0x49A) = (u8) M2C_FIELD(temp_r5_10, u8 *, 0x252);
            temp_r5_11 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_11, u8 *, 0x5BA) = (u8) M2C_FIELD(temp_r5_11, u8 *, 0x372);
            temp_r5_12 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_12, u8 *, 0x49B) = (u8) M2C_FIELD(temp_r5_12, u8 *, 0x253);
            temp_r5_13 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_13, u8 *, 0x5BB) = (u8) M2C_FIELD(temp_r5_13, u8 *, 0x373);
            temp_r5_14 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_14, u8 *, 0x49C) = (u8) M2C_FIELD(temp_r5_14, u8 *, 0x254);
            temp_r5_15 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_15, u8 *, 0x5BC) = (u8) M2C_FIELD(temp_r5_15, u8 *, 0x374);
            temp_r5_16 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_16, u8 *, 0x49D) = (u8) M2C_FIELD(temp_r5_16, u8 *, 0x255);
            temp_r5_17 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_17, u8 *, 0x5BD) = (u8) M2C_FIELD(temp_r5_17, u8 *, 0x375);
            temp_r5_18 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_18, u8 *, 0x49E) = (u8) M2C_FIELD(temp_r5_18, u8 *, 0x256);
            temp_r5_19 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_19, u8 *, 0x5BE) = (u8) M2C_FIELD(temp_r5_19, u8 *, 0x376);
            temp_r5_20 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_20, u8 *, 0x49F) = (u8) M2C_FIELD(temp_r5_20, u8 *, 0x257);
            temp_r5_21 = lbl_80386450 + phi_r4_5;
            M2C_FIELD(temp_r5_21, u8 *, 0x5BF) = (u8) M2C_FIELD(temp_r5_21, u8 *, 0x377);
            temp_ctr_5 = phi_ctr_5 - 1;
            phi_r4_5 += 8;
            phi_ctr_5 = temp_ctr_5;
        } while (temp_ctr_5 != 0);
        M2C_FIELD(lbl_80386450, s32 *, 0x6D8) = (s32) M2C_FIELD(lbl_80386450, s32 *, 0x490);
    }
}
