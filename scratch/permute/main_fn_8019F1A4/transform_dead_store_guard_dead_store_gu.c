#include "types.h"

extern M2C_UNK memset();  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8034DA78;

u32 fn_8019F1A4(u32 arg0, u32 arg1) {
    s32 temp_ctr_2;
    s32 temp_ctr_3;
    s32 temp_ctr_4;
    s32 temp_ctr_5;
    s32 temp_ctr_6;
    s32 temp_r3_16;
    s32 temp_r3_17;
    s32 temp_r3_18;
    s32 temp_r3_19;
    s32 temp_r3_20;
    s32 temp_r3_21;
    s32 temp_r3_22;
    s32 temp_r3_23;
    s32 temp_r3_7;
    s32 temp_r4;
    s32 temp_r4_10;
    s32 temp_r4_11;
    s32 temp_r4_12;
    s32 temp_r4_13;
    s32 temp_r4_14;
    s32 temp_r4_15;
    void *phi_r5_2;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r4_8;
    s32 temp_r4_9;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    s32 temp_r8_5;
    s32 temp_r8_6;
    s32 temp_r8_7;
    s32 temp_r8_8;
    s32 temp_r8_9;
    u32 temp_ctr;
    u8 *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_12;
    u8 *temp_r3_13;
    u8 *temp_r3_14;
    u8 *temp_r3_15;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    void *temp_r3_8;
    u8 *temp_r3_9;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *temp_r7_4;
    u8 *temp_r7_5;
    u8 *temp_r7_6;
    u8 *temp_r7_7;
    u8 *temp_r8_10;
    u8 *temp_r8_11;
    u8 *temp_r8_12;
    u8 *temp_r8_13;
    u8 *temp_r8_14;
    u8 *temp_r8_15;
    u8 *temp_r8_16;
    u8 *temp_r9;
    u8 *temp_r9_2;
    u8 *temp_r9_3;
    u8 *temp_r9_4;
    u8 *temp_r9_5;
    u8 *temp_r9_6;
    u8 *temp_r9_7;
    s32 phi_r6;
    u8 *phi_r6_2;
    u8 *phi_r7;
    u32 phi_ctr;
    s32 phi_r8;
    s32 *phi_r3;
    u8 *phi_r4;
    s32 phi_ctr_2;
    u8 *phi_r9;
    s32 phi_ctr_3;
    s32 phi_r8_2;
    void *phi_r7_2;
    u8 *phi_r8_3;
    s32 phi_ctr_4;
    void *phi_r5;
    s32 phi_r4_2;
    s32 temp_r4_16;
    u8 *phi_r3_2;
    s32 phi_ctr_5;
    s32 phi_r4_3;
    void *phi_r6_3;
    u8 *phi_r7_3;
    s32 phi_ctr_6;
    void *phi_r4_4;
    s32 phi_r3_3;
    void *phi_r4_5;
    s32 phi_r8_4;
    s32 phi_r8_5;
    s32 phi_r4_6;
    s32 phi_r4_7;
    s32 phi_r3_4;

    temp_r3 = (u8 *)&lbl_8034DA78 + 0x9D0;
    phi_r6 = 0;
    if ((s8) M2C_FIELD(&lbl_8034DA78, u8 *, 0x9D0) != 0) {
        temp_r3_2 = temp_r3 + 0x2F8;
        phi_r6 = 1;
        if ((s8) M2C_FIELD(temp_r3, u8 *, 0x2F8) != 0) {
            temp_r3_3 = temp_r3_2 + 0x2F8;
            phi_r6 = 2;
            if ((s8) M2C_FIELD(temp_r3_2, u8 *, 0x2F8) != 0) {
                temp_r3_4 = temp_r3_3 + 0x2F8;
                phi_r6 = 3;
                if ((s8) M2C_FIELD(temp_r3_3, u8 *, 0x2F8) != 0) {
                    temp_r3_5 = temp_r3_4 + 0x2F8;
                    phi_r6 = 4;
                    if ((s8) M2C_FIELD(temp_r3_4, u8 *, 0x2F8) != 0) {
                        temp_r3_6 = temp_r3_5 + 0x2F8;
                        phi_r6 = 5;
                        if ((s8) M2C_FIELD(temp_r3_5, u8 *, 0x2F8) != 0) {
                            phi_r6 = 6;
                            if ((s8) M2C_FIELD(temp_r3_6, u8 *, 0x2F8) != 0) {
                                phi_r6 = 7;
                                if ((s8) M2C_FIELD((temp_r3_6 + 0x2F8), u8 *, 0x2F8) != 0) {
                                    phi_r6 = 8;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (phi_r6 == 8) {
        return 0U;
    }
    temp_r30 = (u8 *)&lbl_8034DA78 + 0x9D0 + (phi_r6 * 0x2F8);
    M2C_FIELD(temp_r30, s8 *, 2) = (s8) arg0;
    phi_r8 = 0;
    phi_r8_4 = 0;
    if ((s32) arg0 > 0) {
        temp_r3_7 = arg0 - 8;
        if ((s32) arg0 > 8) {
            phi_r6_2 = (void *) arg1;
            phi_r7 = temp_r30;
            phi_ctr = (u32) (temp_r3_7 + 7) >> 3U;
            if (0 < temp_r3_7) {
                do {
                    temp_r8 = phi_r8_4 + 8;
                    M2C_FIELD(phi_r7, s32 *, 4) = (s32) M2C_FIELD(phi_r6_2, s32 *, 0);
                    M2C_FIELD(phi_r7, s32 *, 8) = (s32) M2C_FIELD(phi_r6_2, s32 *, 4);
                    if (M2C_FIELD(phi_r7, s32 *, 8)) M2C_FIELD(phi_r7, s32 *, 0xC) = (s32) M2C_FIELD(phi_r6_2, s32 *, 8);
                    M2C_FIELD(phi_r7, s32 *, 0x10) = (s32) M2C_FIELD(phi_r6_2, s32 *, 0xC);
                    if (M2C_FIELD(phi_r7, s32 *, 0x10)) M2C_FIELD(phi_r7, s32 *, 0x14) = (s32) M2C_FIELD(phi_r6_2, s32 *, 0x10);
                    M2C_FIELD(phi_r7, s32 *, 0x18) = (s32) M2C_FIELD(phi_r6_2, s32 *, 0x14);
                    M2C_FIELD(phi_r7, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r6_2, s32 *, 0x18);
                    M2C_FIELD(phi_r7, s32 *, 0x20) = (s32) M2C_FIELD(phi_r6_2, s32 *, 0x1C);
                    temp_ctr = phi_ctr - 1;
                    phi_r6_2 += 0x20;
                    phi_r7 += 0x20;
                    *((s32 *) &phi_ctr) = temp_ctr;
                    phi_r8 = temp_r8;
                    phi_r8_4 = temp_r8;
                } while (temp_ctr);
            }
        }
        temp_r6 = phi_r8 * 4;
        phi_r3 = (int *) (arg1 + temp_r6);
        phi_r4 = temp_r30 + temp_r6;
        phi_ctr_2 = arg0 - phi_r8;
        if (phi_r8 < (s32) arg0) {
            do {
                M2C_FIELD(phi_r4, s32 *, 4) = (s32) *phi_r3;
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r3 += 4;
                phi_r4 += 4;
                phi_ctr_2 = temp_ctr_2;
            } while (temp_ctr_2 != 0);
        }
    }
    M2C_FIELD(temp_r30, s32 *, 0xC) = (s32) ((s32)0);
    M2C_FIELD(temp_r30, s8 *, 1) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x28) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x30) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x34) = 0x7FFF0000;
    M2C_FIELD(temp_r30, u32 *, 0x48) = fn_8019DC00(0, 0, 4, 4);
    temp_r3_8 = (u8 *)&lbl_8034DA78 + 0x910;
    M2C_FIELD(temp_r30, s32 *, 0x4C) = 3;
    M2C_FIELD(temp_r30, u32 *, 0x58) = arg0;
    M2C_FIELD(temp_r30, s32 *, 0x5C) = 0xAC44;
    M2C_FIELD(temp_r30, s32 *, 0x54) = 4;
    M2C_FIELD(temp_r30, s32 *, 0x50) = 0x12;
    M2C_FIELD(temp_r30, s32 *, 0x44) = (s32) ((s32) ((M2C_FIELD(temp_r30, s32 *, 0x50) - 2) * 8) / (s32) M2C_FIELD(temp_r30, s32 *, 0x54));
    M2C_FIELD(temp_r30, s32 *, 0x60) = 0x7FFF0000;
    M2C_FIELD(temp_r30, s32 *, 0x64) = 0x1F4;
    M2C_FIELD(temp_r30, s32 *, 0x68) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x6C) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x70) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x74) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x78) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x7C) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x38) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x3C) = 0;
    temp_r5 = M2C_FIELD(temp_r30, s32 *, 0x44);
    M2C_FIELD(temp_r30, s32 *, 0x40) = (s32) (temp_r5 * (((s32) (M2C_FIELD(temp_r30, s32 *, 0x60) - 1) / temp_r5) + 1));
    phi_r9 = temp_r3_8;
    phi_ctr_3 = 2;
    phi_r8_2 = 0;
    phi_r3_2 = temp_r3_8;
    phi_r8_5 = 0;
loop_18:
    phi_r7_2 = phi_r9;
    if ((s8) M2C_FIELD(phi_r9, u8 *, 0) != 0) {
        temp_r9 = phi_r9 + 0xC;
        temp_r8_2 = phi_r8_5 + 1;
        phi_r8_2 = temp_r8_2;
        phi_r7_2 = temp_r9;
        if ((s8) M2C_FIELD(phi_r9, u8 *, 0xC) != 0) {
            temp_r9_2 = temp_r9 + 0xC;
            temp_r8_3 = temp_r8_2 + 1;
            phi_r8_2 = temp_r8_3;
            phi_r7_2 = temp_r9_2;
            if ((s8) M2C_FIELD(temp_r9, u8 *, 0xC) != 0) {
                temp_r9_3 = temp_r9_2 + 0xC;
                temp_r8_4 = temp_r8_3 + 1;
                phi_r8_2 = temp_r8_4;
                phi_r7_2 = temp_r9_3;
                if ((s8) M2C_FIELD(temp_r9_2, u8 *, 0xC) != 0) {
                    temp_r9_4 = temp_r9_3 + 0xC;
                    temp_r8_5 = temp_r8_4 + 1;
                    phi_r8_2 = temp_r8_5;
                    phi_r7_2 = temp_r9_4;
                    if ((s8) M2C_FIELD(temp_r9_3, u8 *, 0xC) != 0) {
                        temp_r9_5 = temp_r9_4 + 0xC;
                        temp_r8_6 = temp_r8_5 + 1;
                        phi_r8_2 = temp_r8_6;
                        phi_r7_2 = temp_r9_5;
                        if ((s8) M2C_FIELD(temp_r9_4, u8 *, 0xC) != 0) {
                            temp_r9_6 = temp_r9_5 + 0xC;
                            temp_r8_7 = temp_r8_6 + 1;
                            phi_r8_2 = temp_r8_7;
                            phi_r7_2 = temp_r9_6;
                            if ((s8) M2C_FIELD(temp_r9_5, u8 *, 0xC) != 0) {
                                temp_r9_7 = temp_r9_6 + 0xC;
                                temp_r8_8 = temp_r8_7 + 1;
                                phi_r8_2 = temp_r8_8;
                                phi_r7_2 = temp_r9_7;
                                if ((s8) M2C_FIELD(temp_r9_6, u8 *, 0xC) != 0) {
                                    temp_r8_9 = temp_r8_8 + 1;
                                    temp_ctr_3 = phi_ctr_3 - 1;
                                    phi_r9 = temp_r9_7 + 0xC;
                                    phi_ctr_3 = temp_ctr_3;
                                    phi_r8_2 = temp_r8_9;
                                    phi_r8_2 = temp_r8_9;
                                    phi_r8_5 = temp_r8_9;
                                    if (temp_ctr_3 != 0) {
                                        goto loop_18;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (!(phi_r8_2 >= 0x10)) {

    } else {
        phi_r7_2 = NULL;
    }
    if (phi_r7_2 == NULL) {
        phi_r5_2 = NULL;
    } else {
        phi_r8_3 = (u8 *)&lbl_8034DA78 + 0x10;
        phi_ctr_4 = 2;
        phi_r4_2 = 0;
        phi_r4_6 = 0;
loop_33:
        phi_r5 = phi_r8_3;
        phi_r5_2 = phi_r8_3;
        if ((s8) M2C_FIELD(phi_r8_3, u8 *, 0) != 0) {
            temp_r8_10 = phi_r8_3 + 0x90;
            temp_r4 = phi_r4_6 + 1;
            phi_r5 = temp_r8_10;
            phi_r4_2 = temp_r4;
            phi_r5_2 = temp_r8_10;
            if ((s8) M2C_FIELD(phi_r8_3, u8 *, 0x90) != 0) {
                temp_r8_11 = temp_r8_10 + 0x90;
                temp_r4_2 = temp_r4 + 1;
                phi_r5 = temp_r8_11;
                phi_r4_2 = temp_r4_2;
                phi_r5_2 = temp_r8_11;
                if ((s8) M2C_FIELD(temp_r8_10, u8 *, 0x90) != 0) {
                    temp_r8_12 = temp_r8_11 + 0x90;
                    temp_r4_3 = temp_r4_2 + 1;
                    phi_r5 = temp_r8_12;
                    phi_r4_2 = temp_r4_3;
                    phi_r5_2 = temp_r8_12;
                    if ((s8) M2C_FIELD(temp_r8_11, u8 *, 0x90) != 0) {
                        temp_r8_13 = temp_r8_12 + 0x90;
                        temp_r4_4 = temp_r4_3 + 1;
                        phi_r5 = temp_r8_13;
                        phi_r4_2 = temp_r4_4;
                        phi_r5_2 = temp_r8_13;
                        if ((s8) M2C_FIELD(temp_r8_12, u8 *, 0x90) != 0) {
                            temp_r8_14 = temp_r8_13 + 0x90;
                            temp_r4_5 = temp_r4_4 + 1;
                            phi_r5 = temp_r8_14;
                            phi_r4_2 = temp_r4_5;
                            phi_r5_2 = temp_r8_14;
                            if ((s8) M2C_FIELD(temp_r8_13, u8 *, 0x90) != 0) {
                                temp_r8_15 = temp_r8_14 + 0x90;
                                temp_r4_6 = temp_r4_5 + 1;
                                phi_r5 = temp_r8_15;
                                phi_r4_2 = temp_r4_6;
                                phi_r5_2 = temp_r8_15;
                                if ((s8) M2C_FIELD(temp_r8_14, u8 *, 0x90) != 0) {
                                    temp_r8_16 = temp_r8_15 + 0x90;
                                    temp_r4_7 = temp_r4_6 + 1;
                                    phi_r5 = temp_r8_16;
                                    phi_r4_2 = temp_r4_7;
                                    phi_r5_2 = temp_r8_16;
                                    if ((s8) M2C_FIELD(temp_r8_15, u8 *, 0x90) != 0) {
                                        temp_r4_8 = temp_r4_7 + 1;
                                        temp_ctr_4 = phi_ctr_4 - 1;
                                        phi_r8_3 = temp_r8_16 + 0x90;
                                        phi_ctr_4 = temp_ctr_4;
                                        phi_r4_2 = temp_r4_8;
                                        phi_r4_2 = temp_r4_8;
                                        phi_r4_6 = temp_r4_8;
                                        if (temp_ctr_4 != 0) {
                                            goto loop_33;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        M2C_FIELD(phi_r5, s32 *, 0x14) = (s32) M2C_FIELD(temp_r30, s32 *, 0x44);
        M2C_FIELD(phi_r5, void **, 0x88) = phi_r7_2;
        if (phi_r4_2 < 0x10) {
            M2C_FIELD(phi_r5, s8 *, 0) = 1;
        } else {
            phi_r5_2 = NULL;
        }
    }
    M2C_FIELD(temp_r30, void **, 0x80) = phi_r5_2;
    phi_ctr_5 = 2;
    phi_r4_3 = 0;
    phi_r4_7 = 0;
loop_46:
    phi_r6_3 = phi_r3_2;
    if ((s8) M2C_FIELD(phi_r3_2, u8 *, 0) != 0) {
        temp_r3_9 = phi_r3_2 + 0xC;
        temp_r4_9 = phi_r4_7 + 1;
        phi_r4_3 = temp_r4_9;
        phi_r6_3 = temp_r3_9;
        if ((s8) M2C_FIELD(phi_r3_2, u8 *, 0xC) != 0) {
            temp_r3_10 = temp_r3_9 + 0xC;
            temp_r4_10 = temp_r4_9 + 1;
            phi_r4_3 = temp_r4_10;
            phi_r6_3 = temp_r3_10;
            if ((s8) M2C_FIELD(temp_r3_9, u8 *, 0xC) != 0) {
                temp_r3_11 = temp_r3_10 + 0xC;
                temp_r4_11 = temp_r4_10 + 1;
                phi_r4_3 = temp_r4_11;
                phi_r6_3 = temp_r3_11;
                if ((s8) M2C_FIELD(temp_r3_10, u8 *, 0xC) != 0) {
                    temp_r3_12 = temp_r3_11 + 0xC;
                    temp_r4_12 = temp_r4_11 + 1;
                    phi_r4_3 = temp_r4_12;
                    phi_r6_3 = temp_r3_12;
                    if ((s8) M2C_FIELD(temp_r3_11, u8 *, 0xC) != 0) {
                        temp_r3_13 = temp_r3_12 + 0xC;
                        temp_r4_13 = temp_r4_12 + 1;
                        phi_r4_3 = temp_r4_13;
                        phi_r6_3 = temp_r3_13;
                        if ((s8) M2C_FIELD(temp_r3_12, u8 *, 0xC) != 0) {
                            temp_r3_14 = temp_r3_13 + 0xC;
                            temp_r4_14 = temp_r4_13 + 1;
                            phi_r4_3 = temp_r4_14;
                            phi_r6_3 = temp_r3_14;
                            if ((s8) M2C_FIELD(temp_r3_13, u8 *, 0xC) != 0) {
                                temp_r3_15 = temp_r3_14 + 0xC;
                                temp_r4_15 = temp_r4_14 + 1;
                                phi_r4_3 = temp_r4_15;
                                phi_r6_3 = temp_r3_15;
                                if ((s8) M2C_FIELD(temp_r3_14, u8 *, 0xC) != 0) {
                                    temp_r4_16 = temp_r4_15 + 1;
                                    temp_ctr_5 = phi_ctr_5 - 1;
                                    phi_r3_2 = temp_r3_15 + 0xC;
                                    phi_ctr_5 = temp_ctr_5;
                                    phi_r4_3 = temp_r4_16;
                                    phi_r4_3 = temp_r4_16;
                                    phi_r4_7 = temp_r4_16;
                                    if (temp_ctr_5 != 0) {
                                        goto loop_46;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (phi_r4_3 < 0x10) {

    } else {
        phi_r6_3 = NULL;
    }
    if (phi_r6_3 == NULL) {
        phi_r4_5 = NULL;
    } else {
        phi_r7_3 = (u8 *)&lbl_8034DA78 + 0x10;
        phi_ctr_6 = 2;
        phi_r3_3 = 0;
        phi_r3_4 = 0;
loop_61:
        phi_r4_4 = phi_r7_3;
        phi_r4_5 = phi_r7_3;
        if ((s8) M2C_FIELD(phi_r7_3, u8 *, 0) != 0) {
            temp_r7 = phi_r7_3 + 0x90;
            temp_r3_16 = phi_r3_4 + 1;
            phi_r4_4 = temp_r7;
            phi_r3_3 = temp_r3_16;
            phi_r4_5 = temp_r7;
            if ((s8) M2C_FIELD(phi_r7_3, u8 *, 0x90) != 0) {
                temp_r7_2 = temp_r7 + 0x90;
                temp_r3_17 = temp_r3_16 + 1;
                phi_r4_4 = temp_r7_2;
                phi_r3_3 = temp_r3_17;
                phi_r4_5 = temp_r7_2;
                if ((s8) M2C_FIELD(temp_r7, u8 *, 0x90) != 0) {
                    temp_r7_3 = temp_r7_2 + 0x90;
                    temp_r3_18 = temp_r3_17 + 1;
                    phi_r4_4 = temp_r7_3;
                    phi_r3_3 = temp_r3_18;
                    phi_r4_5 = temp_r7_3;
                    if ((s8) M2C_FIELD(temp_r7_2, u8 *, 0x90) != 0) {
                        temp_r7_4 = temp_r7_3 + 0x90;
                        temp_r3_19 = temp_r3_18 + 1;
                        phi_r4_4 = temp_r7_4;
                        phi_r3_3 = temp_r3_19;
                        phi_r4_5 = temp_r7_4;
                        if ((s8) M2C_FIELD(temp_r7_3, u8 *, 0x90) != 0) {
                            temp_r7_5 = temp_r7_4 + 0x90;
                            temp_r3_20 = temp_r3_19 + 1;
                            phi_r4_4 = temp_r7_5;
                            phi_r3_3 = temp_r3_20;
                            phi_r4_5 = temp_r7_5;
                            if ((s8) M2C_FIELD(temp_r7_4, u8 *, 0x90) != 0) {
                                temp_r7_6 = temp_r7_5 + 0x90;
                                temp_r3_21 = temp_r3_20 + 1;
                                phi_r4_4 = temp_r7_6;
                                phi_r3_3 = temp_r3_21;
                                phi_r4_5 = temp_r7_6;
                                if ((s8) M2C_FIELD(temp_r7_5, u8 *, 0x90) != 0) {
                                    temp_r7_7 = temp_r7_6 + 0x90;
                                    temp_r3_22 = temp_r3_21 + 1;
                                    phi_r4_4 = temp_r7_7;
                                    phi_r3_3 = temp_r3_22;
                                    phi_r4_5 = temp_r7_7;
                                    if ((s8) M2C_FIELD(temp_r7_6, u8 *, 0x90) != 0) {
                                        temp_r3_23 = temp_r3_22 + 1;
                                        temp_ctr_6 = phi_ctr_6 - 1;
                                        phi_r7_3 = temp_r7_7 + 0x90;
                                        phi_ctr_6 = temp_ctr_6;
                                        phi_r3_3 = temp_r3_23;
                                        phi_r3_3 = temp_r3_23;
                                        phi_r3_4 = temp_r3_23;
                                        if (temp_ctr_6 != 0) {
                                            goto loop_61;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        M2C_FIELD(phi_r4_4, s32 *, 0x14) = (s32) M2C_FIELD(temp_r30, s32 *, 0x44);
        M2C_FIELD(phi_r4_4, void **, 0x88) = phi_r6_3;
        if (phi_r3_3 < 0x10) {
            M2C_FIELD(phi_r4_4, s8 *, 0) = 1;
        } else {
            phi_r4_5 = NULL;
        }
    }
    M2C_FIELD(temp_r30, void **, 0x84) = phi_r4_5;
    M2C_FIELD(temp_r30, s16 *, 0x2CC) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2C8) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2CE) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2CA) = 0;
    M2C_FIELD(temp_r30, s8 *, 0x2D6) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2E8) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2EA) = -0x80;
    M2C_FIELD(temp_r30, s16 *, 0x2EC) = -0x80;
    memset(temp_r30 + 0x2D7, 0, 0x10, 0);
    M2C_FIELD(temp_r30, s8 *, 0) = 1;
    return (u32) temp_r30;
}
