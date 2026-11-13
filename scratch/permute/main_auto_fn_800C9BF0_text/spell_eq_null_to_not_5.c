#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213C10;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D27E0;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern M2C_UNK lbl_80386170;
extern u32 lbl_80386174;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern u8 lbl_80386195;
extern s32 lbl_803862B4;
extern const f32 lbl_80389394;

extern void *memcpy(...);
    extern M2C_UNK fn_800CA318;
u32 fn_800C9BF0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));


    M2C_UNK sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *temp_r3;
    f32 temp_f29;
    f32 temp_f31;
    s32 *temp_r22;
    s32 *temp_r22_2;
    s32 *temp_r3_10;
    s32 *temp_r3_6;
    u16 temp_r21;
    u16 temp_r21_2;
    u16 temp_r4_2;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r3_5;
    u32 *temp_r3_7;
    u32 *temp_r3_8;
    u32 temp_r3_4;
    u32 temp_r3_9;
    u32 temp_r5_2;
    u32 temp_r5_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 *temp_r24;
    u8 *temp_r24_2;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *temp_r5_3;
    u32 phi_r4;
    M2C_UNK *phi_r29;
    M2C_UNK *phi_r3;
    u8 phi_r4_2;
    u8 phi_r5;
    u32 *phi_r3_2;
    s32 phi_r3_3;
    u8 phi_r0;
    u32 phi_r0_2;
    u32 *phi_r23;
    u32 phi_r0_3;
    s32 phi_r0_4;
    u8 phi_r4_3;
    u8 phi_r5_2;
    u32 *phi_r3_4;
    s32 phi_r3_5;
    u8 phi_r5_3;
    u8 phi_r5_4;
    u32 phi_r3_6;
    u32 *phi_r23_2;
    u32 phi_r0_5;
    s32 *phi_r0_6;
    s32 phi_r0_7;
    u8 phi_r3_7;
    u8 phi_r4_4;
    u32 *phi_r3_8;
    u8 phi_r3_9;
    u8 phi_r5_5;
    u32 phi_r3_10;
    u32 phi_r3_11;
    s32 phi_r22;

    if ((s8) lbl_80386195 == 0) {
        fn_801EF254((u32) &lbl_802D27E0, (u32) fn_800CA318, 0U, 8U, 3U);
        lbl_80386195 = 1;
    }
    temp_r4 = (unsigned char *) (&lbl_80213C10 - 4);
    M2C_STRUCT_COPY((s32) &sp34 + 4, (s32) temp_r4 + 4, 0x50);
    M2C_FIELD((&sp34 + 0x50), s32 *, 4) = (s32) M2C_FIELD((temp_r4 + 0x50), s32 *, 4);
    phi_r4 = 0U;
    phi_r29 = NULL;
    phi_r3 = &sp38;
    phi_r3_11 = (u32) &sp38;
loop_6:
    if ((phi_r4 < 7U) && (phi_r29 == NULL)) {
        if ((s32) arg1 == (s32) M2C_FIELD(phi_r3, u16 *, 4)) {
            phi_r29 = phi_r3;
        }
        temp_r3 = phi_r3 + 0xC;
        phi_r4 += 1;
        phi_r3 = temp_r3;
        phi_r3_11 = (u32) temp_r3;
        goto loop_6;
    }
    if (phi_r29 != NULL) {
        temp_f31 = lbl_80389394;
        phi_r22 = 1;
loop_62:
        temp_r5 = M2C_FIELD(phi_r29, void **, 0);
        temp_r3_2 = M2C_FIELD(temp_r5, u32 **, 0);
        temp_r5_2 = M2C_FIELD(temp_r5, u32 *, 4);
        sp28 = temp_r3_2;
        sp2C = temp_r5_2;
        sp14 = M2C_FIELD(arg5, M2C_UNK *, 0);
        phi_r4_2 = 0U;
        phi_r3_2 = temp_r3_2;
        if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == temp_r5_2)) {
            phi_r4_2 = 1U;
        }
        if (phi_r4_2 == 0) {
            phi_r3_3 = -1;
        } else {
            spC = sp14;
            phi_r5 = 0U;
            if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == sp2C)) {
                phi_r5 = 1U;
            }
            if (phi_r5 != 0) {

            } else {
                phi_r3_2 = NULL;
            }
            phi_r3_3 = fn_800D3944(phi_r3_2, (s32) arg2, (s32) arg3, (s32) arg4, &spC);
        }
        phi_r0 = phi_r3_3 == -1;
        phi_r3_11 = CLZ(-1 - phi_r3_3);
        if ((u8) (phi_r3_3 == -1) != 0) {
            phi_r0 = phi_r22 != 0;
        }
        if (phi_r0 != 0) {
            temp_r24 = M2C_FIELD(phi_r29, void **, 0);
            temp_f29 = (f32) M2C_FIELD(phi_r29, u8 *, 0xA) / temp_f31;
            if (temp_r24 != NULL) {
                M2C_FIELD(temp_r24, u32 **, 0) = NULL;
                temp_r3_3 = M2C_FIELD(temp_r24, u32 **, 0);
                if (temp_r3_3 != NULL) {
                    phi_r0_2 = *temp_r3_3;
                } else {
                    phi_r0_2 = -1U;
                }
                M2C_FIELD(temp_r24, u32 *, 4) = phi_r0_2;
            }
            temp_r22 = lbl_80386178;
            if (temp_r22 != NULL) {
                temp_r21 = *((u8 *)&lbl_802D3FE0 + (M2C_FIELD(phi_r29, u16 *, 6) * 2));
                temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r22, -1, 0x400);
                temp_r3_4 = temp_ret;
                phi_r23 = (u32 *) temp_r3_4;
                if (temp_r3_4 == 0) {
                    phi_r23 = NULL;
                } else {
                    fn_800D664C(temp_r3_4, lbl_803862B4 + (temp_r21 * 4), temp_r22 + 0x58, temp_r22 + 0x38, 1U, (*( f32 *)(void *)&(temp_ret)));
                    if ((u8) M2C_FIELD(temp_r3_4, u8 *, 0x1D6) == 0) {
                        if (temp_r3_4 != 0) {
                            fn_800D65BC(temp_r3_4);
                        }
                        phi_r23 = NULL;
                    }
                }
                if (phi_r23 != NULL) {
                    if (temp_r24 != NULL) {
                        M2C_FIELD(temp_r24, u32 **, 0) = phi_r23;
                        temp_r3_5 = M2C_FIELD(temp_r24, u32 **, 0);
                        if (temp_r3_5 != NULL) {
                            phi_r0_3 = *temp_r3_5;
                        } else {
                            phi_r0_3 = -1U;
                        }
                        M2C_FIELD(temp_r24, u32 *, 4) = phi_r0_3;
                    }
                    fn_800D56C4((u32) phi_r23);
                    M2C_FIELD(phi_r23, s32 **, 0x1AC) = (s32 *) lbl_80386178;
                    temp_r3_6 = M2C_FIELD(phi_r23, s32 **, 0x1AC);
                    if (temp_r3_6 != NULL) {
                        phi_r0_4 = *temp_r3_6;
                    } else {
                        phi_r0_4 = -1;
                    }
                    M2C_FIELD(phi_r23, s32 *, 0x1B0) = phi_r0_4;
                    fn_800D637C(phi_r23, NULL);
                    fn_800D631C(phi_r23, 0, 0);
                    fn_800D624C(phi_r23, ((s32)0));
                    if ((u32) lbl_8038617C != 0U) {
                        M2C_FIELD(phi_r23, u8 *, 0x46) = (u8) (M2C_FIELD(phi_r23, u8 *, 0x46) | 1);
                    }
                    if ((u32) lbl_80386180 != 0U) {
                        fn_800D5B34(phi_r23, 0);
                    }
                    fn_800D59A0(phi_r23, 1, ((s32)0), ((s32)0));
                    M2C_FIELD(phi_r23, u16 *, 0x44) = (u16) (M2C_FIELD(phi_r23, u16 *, 0x44) | 0x100);
                }
            }
            temp_r5_3 = M2C_FIELD(phi_r29, void **, 0);
            temp_r3_7 = M2C_FIELD(temp_r5_3, u32 **, 0);
            temp_r5_4 = M2C_FIELD(temp_r5_3, u32 *, 4);
            sp30 = temp_r3_7;
            sp34 = temp_r5_4;
            phi_r4_3 = 0U;
            phi_r3_4 = temp_r3_7;
            if ((temp_r3_7 != NULL) && ((u32) *temp_r3_7 == temp_r5_4)) {
                phi_r4_3 = 1U;
            }
            if (phi_r4_3 != 0) {
                phi_r5_2 = 0U;
                if ((temp_r3_7 != NULL) && ((u32) *temp_r3_7 == sp34)) {
                    phi_r5_2 = 1U;
                }
                if (phi_r5_2 != 0) {

                } else {
                    phi_r3_4 = NULL;
                }
                phi_r3_5 = fn_800D3B44(phi_r3_4, 0x3F00);
            } else {
                phi_r3_5 = 0;
            }
            if (phi_r3_5 == 0) {
                temp_r24_2 = M2C_FIELD(phi_r29, void **, 0);
                temp_r3_8 = M2C_FIELD(temp_r24_2, u32 **, 0);
                phi_r5_3 = 0U;
                phi_r3_6 = (u32) temp_r3_8;
                if ((temp_r3_8 != NULL) && ((u32) *temp_r3_8 == (u32) M2C_FIELD(temp_r24_2, u32 *, 4))) {
                    phi_r5_3 = 1U;
                }
                if (phi_r5_3 != 0) {
                    phi_r5_4 = 0U;
                    if ((temp_r3_8 != NULL) && ((u32) *temp_r3_8 == (u32) M2C_FIELD(temp_r24_2, u32 *, 4))) {
                        phi_r5_4 = 1U;
                    }
                    if (phi_r5_4 != 0) {

                    } else {
                        phi_r3_6 = 0U;
                    }
                    fn_800D65BC(phi_r3_6);
                }
                M2C_FIELD(temp_r24_2, u32 **, 0) = NULL;
            }
            phi_r22 = 0;
            goto loop_62;
        }
        temp_r4_2 = M2C_FIELD(phi_r29, u16 *, 8);
        if (temp_r4_2 != 0) {
            if (&lbl_80386170 != NULL) {
                M2C_FIELD(&lbl_80386170, u32 **, 0) = NULL;
                M2C_FIELD(&lbl_80386170, s32 *, 4) = -1;
            }
            temp_r22_2 = lbl_80386178;
            if (temp_r22_2 != NULL) {
                temp_r21_2 = *((u8 *)&lbl_802D3FE0 + (temp_r4_2 * 2));
                temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r22_2, -1, 0x400);
                temp_r3_9 = temp_ret_2;
                phi_r23_2 = (u32 *) temp_r3_9;
                if (!temp_r3_9) {
                    phi_r23_2 = NULL;
                } else {
                    fn_800D664C(temp_r3_9, lbl_803862B4 + (temp_r21_2 * 4), (u32) (temp_r22_2 + 0x58), (u32) (temp_r22_2 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret_2)));
                    if ((u8) M2C_FIELD(temp_r3_9, u8 *, 0x1D6) == 0) {
                        if (temp_r3_9 != 0) {
                            fn_800D65BC(temp_r3_9);
                        }
                        phi_r23_2 = NULL;
                    }
                }
                if (phi_r23_2 != NULL) {
                    if (&lbl_80386170 != NULL) {
                        M2C_FIELD(&lbl_80386170, u32 **, 0) = phi_r23_2;
                        if (phi_r23_2 != NULL) {
                            phi_r0_5 = M2C_FIELD(phi_r23_2, u32 *, 0);
                        } else {
                            phi_r0_5 = -1U;
                        }
                        M2C_FIELD(&lbl_80386170, u32 *, 4) = phi_r0_5;
                    }
                    fn_800D56C4((u32) phi_r23_2);
                    if (arg0 != 0) {
                        phi_r0_6 = (s32 *) arg0;
                    } else {
                        phi_r0_6 = lbl_80386178;
                    }
                    M2C_FIELD(phi_r23_2, s32 **, 0x1AC) = phi_r0_6;
                    temp_r3_10 = M2C_FIELD(phi_r23_2, s32 **, 0x1AC);
                    if (temp_r3_10 != NULL) {
                        phi_r0_7 = *temp_r3_10;
                    } else {
                        phi_r0_7 = -1;
                    }
                    M2C_FIELD(phi_r23_2, s32 *, 0x1B0) = phi_r0_7;
                    fn_800D637C(phi_r23_2, (void *) arg2);
                    fn_800D631C(phi_r23_2, (s32) arg3, 0);
                    fn_800D624C(phi_r23_2, ((s32)0));
                    if ((u32) lbl_8038617C != 0U) {
                        M2C_FIELD(phi_r23_2, u8 *, 0x46) = (u8) (M2C_FIELD(phi_r23_2, u8 *, 0x46) | 1);
                    }
                    if ((u32) lbl_80386180 != 0U) {
                        fn_800D5B34(phi_r23_2, 0);
                    }
                    fn_800D59A0(phi_r23_2, 1, ((s32)0), ((s32)0));
                    M2C_FIELD(phi_r23_2, u16 *, 0x44) = (u16) (M2C_FIELD(phi_r23_2, u16 *, 0x44) | 0x100);
                }
            }
            sp20 = M2C_FIELD(&lbl_80386170, u32 **, 0);
            sp24 = lbl_80386174;
            phi_r3_7 = 0U;
            if (((u32 *) M2C_FIELD(&lbl_80386170, u32 **, 0) != NULL) && ((u32) *M2C_FIELD(&lbl_80386170, u32 **, 0) == (u32) lbl_80386174)) {
                phi_r3_7 = 1U;
            }
            if (phi_r3_7 != 0) {
                phi_r4_4 = 0U;
                if ((sp20 != NULL) && ((u32) *sp20 == sp24)) {
                    phi_r4_4 = 1U;
                }
                if (phi_r4_4 != 0) {
                    phi_r3_8 = sp20;
                } else {
                    phi_r3_8 = NULL;
                }
                fn_800D6560(phi_r3_8, (void *) arg4);
            }
            sp10 = M2C_FIELD(arg5, M2C_UNK *, 0);
            sp18 = M2C_FIELD(&lbl_80386170, u32 **, 0);
            sp1C = lbl_80386174;
            phi_r3_9 = 0U;
            phi_r3_11 = 0U;
            if (((u32 *) M2C_FIELD(&lbl_80386170, u32 **, 0) != NULL) && ((u32) *M2C_FIELD(&lbl_80386170, u32 **, 0) == (u32) lbl_80386174)) {
                phi_r3_9 = 1U;
                phi_r3_11 = 1U;
            }
            if (phi_r3_9 != 0) {
                sp8 = sp10;
                phi_r5_5 = 0U;
                if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
                    phi_r5_5 = 1U;
                }
                if (phi_r5_5 != 0) {
                    phi_r3_10 = (u32) sp18;
                } else {
                    phi_r3_10 = 0U;
                }
                phi_r3_11 = fn_800D5908(phi_r3_10, (u32) &sp8, -1U);
            }
        }
    }
    return phi_r3_11;
}
