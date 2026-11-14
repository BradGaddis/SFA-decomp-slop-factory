#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800135E8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_803897F8;
extern "C" f32 lbl_803897FC;
extern "C" const f32 lbl_80389800;

extern "C" u32 fn_800EB4A0(u32 arg0) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    u16 sp14;
    s32 sp10;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f3;
    f32 temp_f3_2;
    u32 *temp_r3;
    u32 *temp_r4_2;
    u8 temp_r0;
    u8 temp_r0_10;
    u8 temp_r0_11;
    u8 temp_r0_12;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r4;
    u8 temp_r6;
    void *temp_r7;
    s32 phi_r23;
    u8 *phi_r30;
    u8 *phi_r29;
    u8 phi_r4;
    f32 *phi_r28;
    f32 phi_f2;
    u8 *phi_r27;
    void **phi_r26;
    u8 *phi_r25;
    u8 *phi_r24;
    f32 phi_f2_2;
    u8 phi_r3;
    s32 phi_r3_2;
    s32 phi_r3_3;
    u32 phi_r0;
    s32 phi_r8;
    u8 *phi_r3_4;
    u8 *phi_r7;
    u8 phi_r5;
    u8 phi_r4_2;
    s32 phi_r4_3;
    s32 phi_r4_4;

    u8 *spC;
    u8 *unksp12;
                    phi_f2_2 = lbl_80389800;
                    phi_f2 = lbl_803897F8;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x3A) != 0) {
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x48);
        if (temp_r0 != 0) {
            phi_r30 = (unsigned char *) (arg0 + ((temp_r0 * 4) & 0x3FC));
        } else {
            phi_r30 = (u8 *) 0;
        }
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x49);
        if (temp_r0_2 != 0) {
            phi_r25 = (unsigned char *) (arg0 + ((temp_r0_2 * 4) & 0x3FC));
        } else {
            phi_r25 = (u8 *) 0;
        }
        temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x4A);
        if (temp_r0_3 != 0) {
            phi_r24 = (unsigned char *) (arg0 + ((temp_r0_3 * 4) & 0x3FC));
        } else {
            phi_r24 = (u8 *) 0;
        }
        temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x4C);
        if (temp_r0_4 != 0) {
            phi_r26 = (void **) (arg0 + ((temp_r0_4 * 4) & 0x3FC));
        } else {
            phi_r26 = (void **) 0;
        }
        temp_r0_5 = M2C_FIELD(arg0, u8 *, 0x4D);
        if (temp_r0_5 != 0) {
            phi_r27 = (unsigned char *) (arg0 + ((temp_r0_5 * 4) & 0x3FC));
        } else {
            phi_r27 = (u8 *) 0;
        }
        temp_r0_6 = M2C_FIELD(arg0, u8 *, 0x4E);
        if (temp_r0_6 != 0) {
            phi_r29 = (unsigned char *) (arg0 + ((temp_r0_6 * 4) & 0x3FC));
        } else {
            phi_r29 = (u8 *) 0;
        }
        temp_r0_7 = M2C_FIELD(arg0, u8 *, 0x4F);
        if (temp_r0_7 != 0) {
            phi_r28 = (float *) (arg0 + ((temp_r0_7 * 4) & 0x3FC));
        } else {
            phi_r28 = (f32 *) 0;
        }
        phi_r23 = 0;
loop_53:
        if (phi_r23 < (s32) M2C_FIELD(arg0, u8 *, 0x3B)) {
            if ((u8) *phi_r30 != 0) {
                temp_r3 = M2C_FIELD(phi_r29, u32 **, 0);
                phi_r4 = 0U;
                if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(phi_r29, u32 *, 4))) {
                    phi_r4 = 1U;
                }
                if (phi_r4 != 0) {
                    temp_f3 = *phi_r28;
                    if (temp_f3 < lbl_803897F8) {
                        temp_f0 = (M2C_FIELD(arg0, f32 *, 0x40) * lbl_80385B08) + temp_f3;
                        if (temp_f0 > lbl_803897F8) {

                        } else {
                            phi_f2 = temp_f0;
                        }
                        *phi_r28 = phi_f2;
                        M2C_FIELD(phi_r27, s8 *, 3) = (s8) (lbl_803897FC * *phi_r28);
                    }
                    temp_r7 = *phi_r26;
                    temp_f10 = M2C_FIELD(temp_r7, f32 *, 0x30);
                    sp18 = M2C_FIELD(temp_r7, f32 *, 0);
                    sp1C = M2C_FIELD(temp_r7, f32 *, 4);
                    sp20 = M2C_FIELD(temp_r7, f32 *, 8);
                    sp24 = M2C_FIELD(temp_r7, f32 *, 0x10);
                    sp28 = M2C_FIELD(temp_r7, f32 *, 0x14);
                    sp2C = M2C_FIELD(temp_r7, f32 *, 0x18);
                    sp30 = M2C_FIELD(temp_r7, f32 *, 0x20);
                    sp34 = M2C_FIELD(temp_r7, f32 *, 0x24);
                    sp38 = M2C_FIELD(temp_r7, f32 *, 0x28);
                    sp3C = temp_f10;
                    sp40 = M2C_FIELD(temp_r7, f32 *, 0x34);
                    sp44 = M2C_FIELD(temp_r7, f32 *, 0x38);
                    M2C_FIELD(phi_r25, f32 *, 0) = (f32) temp_f10;
                    M2C_FIELD(phi_r25, f32 *, 4) = sp40;
                    M2C_FIELD(phi_r25, f32 *, 8) = sp44;
                    fn_800135E8((s32) &sp18, (s32) &sp8, 4, 0);
                    *((s32 *) &sp10) = sp8;
                    M2C_FIELD(phi_r24, s16 *, 0) = (s16) sp10;
                    if (M2C_FIELD(phi_r24, s16 *, 0)) M2C_FIELD(phi_r24, s16 *, 2) = (short) (unksp12);
                    sp14 = (unsigned short) (spC);
                    M2C_FIELD(phi_r24, u16 *, 4) = (unsigned short) (spC);
                } else {
                    temp_f3_2 = *phi_r28;
                    if (temp_f3_2 > lbl_80389800) {
                        temp_f0_2 = -((M2C_FIELD(arg0, f32 *, 0x44) * lbl_80385B08) - temp_f3_2);
                        if (temp_f0_2 < lbl_80389800) {

                        } else {
                            phi_f2_2 = temp_f0_2;
                        }
                        *phi_r28 = phi_f2_2;
                        M2C_FIELD(phi_r27, s8 *, 3) = (s8) (lbl_803897FC * *phi_r28);
                    }
                    if (lbl_80389800 == *phi_r28) {
                        ((s32)0);
                        phi_r3 = 0U;
                        if ((f32) phi_r23 == lbl_80389800) {
                            ((s32)0);
                            if ((f32) phi_r23 == (f32) (M2C_FIELD(arg0, u8 *, 0x3B) - 1)) {
                                phi_r3 = 1U;
                            }
                        }
                        if (phi_r3 != 0) {
                            temp_r0_8 = M2C_FIELD(arg0, u8 *, 0x48);
                            if (temp_r0_8 != 0) {
                                phi_r3_2 = arg0 + ((temp_r0_8 * 4) & 0x3FC);
                            } else {
                                phi_r3_2 = 0;
                            }
                            if ((u8) M2C_FIELD(phi_r3_2 + phi_r23, M2C_UNK *, 0) != 0) {
                                M2C_FIELD(arg0, u8 *, 0x3C) = (u8) (M2C_FIELD(arg0, u8 *, 0x3C) - 1);
                                temp_r0_9 = M2C_FIELD(arg0, u8 *, 0x48);
                                if (temp_r0_9 != 0) {
                                    phi_r3_3 = arg0 + ((temp_r0_9 * 4) & 0x3FC);
                                } else {
                                    phi_r3_3 = 0;
                                }
                                M2C_FIELD(phi_r3_3 + phi_r23, M2C_UNK *, 0) = 0;
                            }
                        }
                    }
                }
            }
            phi_r23 += 1;
            phi_r30 += 1;
            phi_r29 += 8;
            phi_r28 += 4;
            phi_r27 += 4;
            phi_r26 += 4;
            phi_r25 += 0xC;
            phi_r24 += 6;
            goto loop_53;
        }
    } else {
        temp_r4 = M2C_FIELD(arg0, u8 *, 0x4E);
        if (temp_r4 != 0) {
            phi_r0 = arg0 + ((temp_r4 * 4) & 0x3FC);
        } else {
            phi_r0 = 0U;
        }
        if (phi_r0 != 0U) {
            temp_r0_10 = M2C_FIELD(arg0, u8 *, 0x48);
            if (temp_r0_10 != 0) {
                phi_r3_4 = (unsigned char *) (arg0 + ((temp_r0_10 * 4) & 0x3FC));
            } else {
                phi_r3_4 = (u8 *) 0;
            }
            if (temp_r4 != 0) {
                phi_r7 = (unsigned char *) (arg0 + ((temp_r4 * 4) & 0x3FC));
            } else {
                phi_r7 = (u8 *) 0;
            }
            phi_r8 = 0;
loop_84:
            temp_r6 = M2C_FIELD(arg0, u8 *, 0x3B);
            if (phi_r8 < (s32) temp_r6) {
                if ((u8) *phi_r3_4 != 0) {
                    temp_r4_2 = M2C_FIELD(phi_r7, u32 **, 0);
                    phi_r5 = 0U;
                    if ((temp_r4_2 != NULL) && ((u32) *temp_r4_2 == (u32) M2C_FIELD(phi_r7, u32 *, 4))) {
                        phi_r5 = 1U;
                    }
                    if (phi_r5 == 0) {
                        ((s32)0);
                        phi_r4_2 = 0U;
                        if ((f32) phi_r8 == lbl_80389800) {
                            ((s32)0);
                            if ((f32) phi_r8 == (f32) (temp_r6 - 1)) {
                                phi_r4_2 = 1U;
                            }
                        }
                        if (phi_r4_2 != 0) {
                            temp_r0_11 = M2C_FIELD(arg0, u8 *, 0x48);
                            if (temp_r0_11 != 0) {
                                phi_r4_3 = arg0 + ((temp_r0_11 * 4) & 0x3FC);
                            } else {
                                phi_r4_3 = 0;
                            }
                            if ((u8) M2C_FIELD(phi_r4_3 + phi_r8, M2C_UNK *, 0) != 0) {
                                M2C_FIELD(arg0, u8 *, 0x3C) = (u8) (M2C_FIELD(arg0, u8 *, 0x3C) - 1);
                                temp_r0_12 = M2C_FIELD(arg0, u8 *, 0x48);
                                if (temp_r0_12 != 0) {
                                    phi_r4_4 = arg0 + ((temp_r0_12 * 4) & 0x3FC);
                                } else {
                                    phi_r4_4 = 0;
                                }
                                M2C_FIELD(phi_r4_4 + phi_r8, M2C_UNK *, 0) = 0;
                            }
                        }
                    }
                }
                phi_r8 += 1;
                phi_r3_4 += 1;
                phi_r7 += 8;
                goto loop_84;
            }
        }
    }
    return (u32) M2C_FIELD(arg0, u8 *, 0x3C);
}
