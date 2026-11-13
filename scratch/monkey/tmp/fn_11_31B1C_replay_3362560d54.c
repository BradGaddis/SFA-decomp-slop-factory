#include "types.h"

extern u8 *lbl_80386450;

void fn_11_31B1C(void) {
    s32 *var_r3_2;
    s32 *var_r4;
    s32 *var_r4_3;
    s32 *var_r5_3;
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
    s32 var_r3_3;
    s32 var_r4_4;
    s32 var_r5_2;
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
    u8 temp_r3;
    void *temp_r4;
    void *temp_r5;
    void *temp_r5_10;
    void *temp_r5_11;
    void *temp_r5_12;
    void *temp_r5_13;
    void *temp_r5_14;
    void *temp_r5_15;
    void *temp_r5_16;
    void *temp_r5_17;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    void *temp_r5_5;
    void *temp_r5_6;
    void *temp_r5_7;
    void *temp_r5_8;
    void *temp_r5_9;
    u8 *var_r3;
    u8 *var_r4_2;
    void *var_r5;
    void *var_r6;

    if ((void *) lbl_80386450 != NULL) {
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == 0U) {
            var_r3 = lbl_80386450;
        } else {
            var_r3 = lbl_80386450 + 0x18;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == 0U) {

            } else {
                temp_r0 = M2C_FIELD(var_r3, u32 *, 0x18);
                var_r3 += 0x18;
                if (temp_r0 == 0U) {

                } else {
                    temp_r0_2 = M2C_FIELD(var_r3, u32 *, 0x18);
                    var_r3 += 0x18;
                    if (temp_r0_2 == 0U) {

                    } else {
                        temp_r0_3 = M2C_FIELD(var_r3, u32 *, 0x18);
                        var_r3 += 0x18;
                        if (temp_r0_3 == 0U) {

                        } else {
                            temp_r0_4 = M2C_FIELD(var_r3, u32 *, 0x18);
                            var_r3 += 0x18;
                            if (temp_r0_4 == 0U) {

                            } else {
                                temp_r0_5 = M2C_FIELD(var_r3, u32 *, 0x18);
                                var_r3 += 0x18;
                                if (temp_r0_5 == 0U) {

                                } else {
                                    temp_r0_6 = M2C_FIELD(var_r3, u32 *, 0x18);
                                    var_r3 += 0x18;
                                    if (temp_r0_6 == 0U) {

                                    } else {
                                        var_r3 = NULL;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        var_r5 = NULL;
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == 0U) {
            var_r5 = M2C_FIELD(lbl_80386450, void **, 4);
        } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == 0U) {
            var_r5 = M2C_FIELD(lbl_80386450, void **, 0x1C);
        } else {
            temp_r4 = lbl_80386450 + 0x30;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == 0U) {
                var_r5 = M2C_FIELD(temp_r4, void **, 4);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x18) == 0U) {
                var_r5 = M2C_FIELD(temp_r4, void **, 0x1C);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x30) == 0U) {
                var_r5 = M2C_FIELD(temp_r4, void **, 0x34);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x48) == 0U) {
                var_r5 = M2C_FIELD(temp_r4, void **, 0x4C);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x60) == 0U) {
                var_r5 = M2C_FIELD(temp_r4, void **, 0x64);
            } else if ((u32) M2C_FIELD(temp_r4, u32 *, 0x78) == 0U) {
                var_r5 = M2C_FIELD(temp_r4, void **, 0x7C);
            }
        }
        if (var_r5 != NULL) {
            var_r4 = M2C_FIELD(var_r3, s32 **, 8);
            temp_r0_7 = M2C_FIELD(var_r5, s32 *, 4) * 0xC;
            var_r3_2 = M2C_FIELD(var_r3, s32 **, 0xC);
            var_r5_2 = temp_r0_7 / 4;
            if (var_r5_2 > 0) {
                temp_r0_8 = temp_r0_7 / 32;
                var_ctr = temp_r0_8;
                if (temp_r0_8 != 0) {
                    do {
                        M2C_FIELD(var_r3_2, s32 *, 0) = M2C_FIELD(var_r4, s32 *, 0);
                        M2C_FIELD(var_r3_2, s32 *, 4) = (s32) M2C_FIELD(var_r4, s32 *, 4);
                        M2C_FIELD(var_r3_2, s32 *, 8) = (s32) M2C_FIELD(var_r4, s32 *, 8);
                        M2C_FIELD(var_r3_2, s32 *, 0xC) = (s32) M2C_FIELD(var_r4, s32 *, 0xC);
                        M2C_FIELD(var_r3_2, s32 *, 0x10) = (s32) M2C_FIELD(var_r4, s32 *, 0x10);
                        M2C_FIELD(var_r3_2, s32 *, 0x14) = (s32) M2C_FIELD(var_r4, s32 *, 0x14);
                        M2C_FIELD(var_r3_2, s32 *, 0x18) = (s32) M2C_FIELD(var_r4, s32 *, 0x18);
                        temp_r0_9 = M2C_FIELD(var_r4, s32 *, 0x1C);
                        var_r4 += 0x20;
                        M2C_FIELD(var_r3_2, s32 *, 0x1C) = temp_r0_9;
                        var_r3_2 += 0x20;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                    var_r5_2 &= 7;
                    if (var_r5_2 != 0) {
                        goto block_39;
                    }
                } else {
block_39:
                    var_ctr_2 = var_r5_2;
                    do {
                        temp_r0_10 = *var_r4;
                        var_r4 += 4;
                        *var_r3_2 = temp_r0_10;
                        var_r3_2 += 4;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
            }
        }
        temp_r3 = M2C_FIELD(lbl_80386450, u8 *, 0xC4);
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == temp_r3) {
            var_r4_2 = lbl_80386450;
        } else {
            var_r4_2 = lbl_80386450 + 0x18;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == temp_r3) {

            } else {
                temp_r0_11 = M2C_FIELD(var_r4_2, u32 *, 0x18);
                var_r4_2 += 0x18;
                if (temp_r0_11 == temp_r3) {

                } else {
                    temp_r0_12 = M2C_FIELD(var_r4_2, u32 *, 0x18);
                    var_r4_2 += 0x18;
                    if (temp_r0_12 == temp_r3) {

                    } else {
                        temp_r0_13 = M2C_FIELD(var_r4_2, u32 *, 0x18);
                        var_r4_2 += 0x18;
                        if (temp_r0_13 == temp_r3) {

                        } else {
                            temp_r0_14 = M2C_FIELD(var_r4_2, u32 *, 0x18);
                            var_r4_2 += 0x18;
                            if (temp_r0_14 == temp_r3) {

                            } else {
                                temp_r0_15 = M2C_FIELD(var_r4_2, u32 *, 0x18);
                                var_r4_2 += 0x18;
                                if (temp_r0_15 == temp_r3) {

                                } else {
                                    temp_r0_16 = M2C_FIELD(var_r4_2, u32 *, 0x18);
                                    var_r4_2 += 0x18;
                                    if (temp_r0_16 == temp_r3) {

                                    } else {
                                        var_r4_2 = NULL;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        var_r6 = NULL;
        if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == temp_r3) {
            var_r6 = M2C_FIELD(lbl_80386450, void **, 4);
        } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == temp_r3) {
            var_r6 = M2C_FIELD(lbl_80386450, void **, 0x1C);
        } else {
            temp_r5 = lbl_80386450 + 0x30;
            if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == temp_r3) {
                var_r6 = M2C_FIELD(temp_r5, void **, 4);
            } else if ((u32) M2C_FIELD(temp_r5, u32 *, 0x18) == temp_r3) {
                var_r6 = M2C_FIELD(temp_r5, void **, 0x1C);
            } else if ((u32) M2C_FIELD(temp_r5, u32 *, 0x30) == temp_r3) {
                var_r6 = M2C_FIELD(temp_r5, void **, 0x34);
            } else if ((u32) M2C_FIELD(temp_r5, u32 *, 0x48) == temp_r3) {
                var_r6 = M2C_FIELD(temp_r5, void **, 0x4C);
            } else if ((u32) M2C_FIELD(temp_r5, u32 *, 0x60) == temp_r3) {
                var_r6 = M2C_FIELD(temp_r5, void **, 0x64);
            } else if ((u32) M2C_FIELD(temp_r5, u32 *, 0x78) == temp_r3) {
                var_r6 = M2C_FIELD(temp_r5, void **, 0x7C);
            }
        }
        if (var_r6 != NULL) {
            var_r5_3 = M2C_FIELD(var_r4_2, s32 **, 8);
            temp_r0_17 = M2C_FIELD(var_r6, s32 *, 4) * 0xC;
            var_r4_3 = M2C_FIELD(var_r4_2, s32 **, 0xC);
            temp_r0_18 = temp_r0_17 / 4;
            var_r3_3 = temp_r0_18;
            if (temp_r0_18 > 0) {
                temp_r0_19 = temp_r0_17 / 32;
                var_ctr_3 = temp_r0_19;
                if (temp_r0_19 != 0) {
                    do {
                        M2C_FIELD(var_r4_3, s32 *, 0) = M2C_FIELD(var_r5_3, s32 *, 0);
                        M2C_FIELD(var_r4_3, s32 *, 4) = (s32) M2C_FIELD(var_r5_3, s32 *, 4);
                        M2C_FIELD(var_r4_3, s32 *, 8) = (s32) M2C_FIELD(var_r5_3, s32 *, 8);
                        M2C_FIELD(var_r4_3, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_3, s32 *, 0xC);
                        M2C_FIELD(var_r4_3, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x10);
                        M2C_FIELD(var_r4_3, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x14);
                        M2C_FIELD(var_r4_3, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x18);
                        temp_r0_20 = M2C_FIELD(var_r5_3, s32 *, 0x1C);
                        var_r5_3 += 0x20;
                        M2C_FIELD(var_r4_3, s32 *, 0x1C) = temp_r0_20;
                        var_r4_3 += 0x20;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                    var_r3_3 &= 7;
                    if (var_r3_3 != 0) {
                        goto block_79;
                    }
                } else {
block_79:
                    var_ctr_4 = var_r3_3;
                    do {
                        temp_r0_21 = *var_r5_3;
                        var_r5_3 += 4;
                        *var_r4_3 = temp_r0_21;
                        var_r4_3 += 4;
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                }
            }
        }
        var_r4_4 = 0;
        var_ctr_5 = 0x24;
        do {
            temp_r5_2 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_2, u8 *, 0x498) = (u8) M2C_FIELD(temp_r5_2, u8 *, 0x250);
            temp_r5_3 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_3, u8 *, 0x5B8) = (u8) M2C_FIELD(temp_r5_3, u8 *, 0x370);
            temp_r5_4 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_4, u8 *, 0x499) = (u8) M2C_FIELD(temp_r5_4, u8 *, 0x251);
            temp_r5_5 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_5, u8 *, 0x5B9) = (u8) M2C_FIELD(temp_r5_5, u8 *, 0x371);
            temp_r5_6 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_6, u8 *, 0x49A) = (u8) M2C_FIELD(temp_r5_6, u8 *, 0x252);
            temp_r5_7 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_7, u8 *, 0x5BA) = (u8) M2C_FIELD(temp_r5_7, u8 *, 0x372);
            temp_r5_8 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_8, u8 *, 0x49B) = (u8) M2C_FIELD(temp_r5_8, u8 *, 0x253);
            temp_r5_9 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_9, u8 *, 0x5BB) = (u8) M2C_FIELD(temp_r5_9, u8 *, 0x373);
            temp_r5_10 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_10, u8 *, 0x49C) = (u8) M2C_FIELD(temp_r5_10, u8 *, 0x254);
            temp_r5_11 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_11, u8 *, 0x5BC) = (u8) M2C_FIELD(temp_r5_11, u8 *, 0x374);
            temp_r5_12 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_12, u8 *, 0x49D) = (u8) M2C_FIELD(temp_r5_12, u8 *, 0x255);
            temp_r5_13 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_13, u8 *, 0x5BD) = (u8) M2C_FIELD(temp_r5_13, u8 *, 0x375);
            temp_r5_14 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_14, u8 *, 0x49E) = (u8) M2C_FIELD(temp_r5_14, u8 *, 0x256);
            temp_r5_15 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_15, u8 *, 0x5BE) = (u8) M2C_FIELD(temp_r5_15, u8 *, 0x376);
            temp_r5_16 = lbl_80386450 + var_r4_4;
            M2C_FIELD(temp_r5_16, u8 *, 0x49F) = (u8) M2C_FIELD(temp_r5_16, u8 *, 0x257);
            temp_r5_17 = lbl_80386450 + var_r4_4;
            var_r4_4 += 8;
            M2C_FIELD(temp_r5_17, u8 *, 0x5BF) = (u8) M2C_FIELD(temp_r5_17, u8 *, 0x377);
            var_ctr_5 -= 1;
        } while (var_ctr_5 != 0);
        M2C_FIELD(lbl_80386450, s32 *, 0x6D8) = (s32) M2C_FIELD(lbl_80386450, s32 *, 0x490);
    }
}
