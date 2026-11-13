#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80212970;
__declspec(section ".data") extern M2C_UNK lbl_802131CC;
__declspec(section ".data") extern M2C_UNK lbl_802133AC;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D2740;
__declspec(section ".data") extern M2C_UNK lbl_802D2790;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern u8 lbl_8038618C;
extern s32 lbl_80386190;
extern u8 lbl_80386194;
extern s32 lbl_803862B4;
extern const s32 lbl_8038936C;
extern const f32 lbl_8038938C;
extern const f32 lbl_80389394;
extern const f32 lbl_803893A4;
extern const f32 lbl_803893D4;
extern const f32 lbl_80389448;
extern const f32 lbl_8038944C;
extern const f32 lbl_80389450;
extern const f32 lbl_80389454;
extern const f32 lbl_80389460;

extern void *memcpy(...);
    extern M2C_UNK fn_800CA318;
void fn_800CFAD4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u8 *unksp10A;
    u8 sp_frame[16] __attribute__((aligned(16)));


    M2C_UNK sp11C;
    s32 sp118;
    s32 sp114;
    s32 sp110;
    s32 sp10C;
    s32 sp108;
    f32 sp104;
    f32 sp100;
    f32 spFC;
    f32 spF8;
    f32 spF4;
    f32 spF0;
    f32 spEC;
    f32 spE8;
    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    s16 spD4;
    s16 spD2;
    s16 spD0;
    s16 spCC;
    s16 spCA;
    s16 spC8;
    u32 spC4;
    u32 *spC0;
    u32 spBC;
    u32 *spB8;
    u32 spB4;
    u32 *spB0;
    u32 spAC;
    u32 *spA8;
    u32 spA4;
    u32 *spA0;
    u32 sp9C;
    u32 *sp98;
    u32 sp94;
    u32 *sp90;
    u32 sp8C;
    u32 *sp88;
    u32 sp84;
    u32 *sp80;
    u32 sp7C;
    u32 *sp78;
    u32 sp74;
    u32 *sp70;
    u32 sp6C;
    u32 *sp68;
    u32 sp64;
    u32 *sp60;
    u32 sp5C;
    u32 *sp58;
    u32 sp54;
    u32 *sp50;
    u32 sp4C;
    u32 *sp48;
    u32 sp44;
    u32 *sp40;
    u32 sp3C;
    u32 *sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f24;
    f32 temp_f24_2;
    s16 temp_r22;
    s16 temp_r25;
    s16 temp_r27;
    s16 temp_r29;
    s32 *temp_r20;
    s32 *temp_r20_2;
    s32 *temp_r28;
    s32 *temp_r3_10;
    s32 *temp_r3_14;
    s32 *temp_r3_16;
    s32 *temp_r3_5;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r0;
    s32 temp_r4_2;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;
    u16 temp_r21;
    u16 temp_r21_2;
    u16 temp_r21_3;
    u32 *temp_r3_11;
    u32 *temp_r3_12;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r3_6;
    u32 *temp_r3_7;
    u32 *temp_r3_9;
    u32 *temp_r4;
    u32 *temp_r5_4;
    u32 temp_r3_13;
    u32 temp_r3_15;
    u32 temp_r3_8;
    u32 temp_r5_3;
    u32 temp_r5_5;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u8 temp_r3;
    u8 *temp_r3_4;
    u8 *temp_r4_3;
    u8 *temp_r5;
    u8 *temp_r7;
    u8 *temp_r8;
    s16 phi_r27;
    s32 *phi_r9;
    s32 phi_ctr;
    u32 phi_r10;
    M2C_UNK *phi_r7;
    u8 phi_r5;
    u32 phi_r22;
    M2C_UNK *phi_r8;
    u8 phi_r5_2;
    s32 phi_ctr_2;
    u8 phi_r5_3;
    u32 phi_r8_2;
    s32 phi_r3;
    u8 *phi_r30;
    u8 phi_r4;
    u8 phi_r5_4;
    u32 *phi_r3_2;
    s32 phi_r3_3;
    u8 phi_r0;
    u32 phi_r0_2;
    u32 *phi_r22_2;
    u32 phi_r0_3;
    s32 phi_r0_4;
    u8 phi_r4_2;
    u8 phi_r4_3;
    u32 *phi_r5_5;
    u8 phi_r4_4;
    u8 phi_r5_6;
    u32 *phi_r3_4;
    s32 phi_r3_5;
    u8 phi_r5_7;
    u8 phi_r5_8;
    u32 phi_r3_6;
    f32 phi_f31;
    f32 phi_f30;
    u32 *phi_r22_3;
    u32 phi_r0_5;
    s32 *phi_r0_6;
    s32 phi_r0_7;
    u8 phi_r4_5;
    u8 phi_r3_7;
    u8 phi_r4_6;
    u32 *phi_r3_8;
    u8 phi_r3_9;
    u8 phi_r4_7;
    s32 phi_r3_10;
    u8 phi_r3_11;
    u8 phi_r4_8;
    u32 *phi_r3_12;
    u8 phi_r3_13;
    u8 phi_r4_9;
    u32 *phi_r3_14;
    f32 phi_f28;
    u8 phi_r3_15;
    u8 phi_r4_10;
    u32 *phi_r3_16;
    u8 phi_r3_17;
    u8 phi_r4_11;
    u32 *phi_r3_18;
    u8 phi_r3_19;
    u8 phi_r4_12;
    u32 *phi_r3_20;
    M2C_UNK *phi_r23;
    u8 phi_r3_21;
    u8 phi_r4_13;
    u32 *phi_r3_22;
    u8 phi_r4_14;
    u32 *phi_r3_23;
    u8 phi_r4_15;
    u32 *phi_r3_24;
    u8 phi_r3_25;
    u8 phi_r4_16;
    u32 *phi_r3_26;
    u32 *phi_r22_4;
    u32 phi_r0_8;
    s32 *phi_r0_9;
    s32 phi_r0_10;
    u8 phi_r4_17;
    u8 phi_r3_27;
    u8 phi_r4_18;
    u32 *phi_r3_28;
    u8 phi_r3_29;
    u8 phi_r4_19;
    s32 phi_r3_30;
    u8 phi_r3_31;
    u8 phi_r4_20;
    u32 *phi_r3_32;
    u8 phi_r3_33;
    u8 phi_r4_21;
    u32 *phi_r3_34;
    u8 phi_r3_35;
    u8 phi_r4_22;
    u32 *phi_r3_36;
    u8 phi_r3_37;
    u8 phi_r4_23;
    u32 *phi_r3_38;
    u8 phi_r3_39;
    u8 phi_r4_24;
    u32 *phi_r3_40;
    u8 phi_r3_41;
    u8 phi_r4_25;
    u32 *phi_r3_42;
    u8 phi_r3_43;
    u8 phi_r4_26;
    u32 *phi_r3_44;
    u8 phi_r3_45;
    u8 phi_r4_27;
    u32 *phi_r3_46;
    s32 phi_r11;
    s32 phi_r6;
    s32 phi_r22_5;

    phi_r23 = (M2C_UNK *) arg4;
    if (arg5 != 0) {
        phi_r27 = M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 0x22);
    } else {
        phi_r27 = (s16) arg1;
    }
    if (arg5 != 0) {
        phi_f31 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 0x24) / lbl_80389394;
    } else {
        phi_f31 = lbl_803893D4;
    }
    if (arg4 == 0) {
        phi_r23 = &lbl_80212970;
    }
    M2C_STRUCT_COPY((s32) &sp118 + 4, (s32) (&lbl_802131CC - 4) + 4, 0x1E0);
    temp_r5 = (unsigned char *) (&sp11C + (phi_r27 * 8));
    temp_r3 = M2C_FIELD(temp_r5, u8 *, 6);
    temp_r22 = M2C_FIELD(temp_r5, s16 *, 0);
    temp_r25 = M2C_FIELD(temp_r5, s16 *, 2);
    phi_r22 = (u32) temp_r22;
    if (temp_r3 != 0) {
        phi_f30 = (f32) temp_r3 / lbl_80389394;
    } else {
        phi_f30 = lbl_803893D4;
    }
    if ((u8) M2C_FIELD(temp_r5, u8 *, 7) != 0) {

    }
    spFC = lbl_8038938C;
    temp_r29 = M2C_FIELD(temp_r5, s16 *, 4);
    sp100 = lbl_8038938C;
    sp104 = lbl_8038938C;
    spF0 = lbl_8038938C;
    spF4 = lbl_8038938C;
    spF8 = lbl_8038938C;
    spD0 = 0;
    spD2 = 0;
    spD4 = 0;
    spC8 = 0;
    spCA = -0x8000;
    spCC = 0;
    if (arg5 != 0) {
        temp_r0 = arg1 * 0x28;
        phi_f28 = lbl_80389448 * ((f32) M2C_FIELD(((u8 *)&lbl_802A3050 + temp_r0), s16 *, 2) / (f32) *((u8 *)&lbl_802A3050 + temp_r0));
    } else {
        phi_f28 = lbl_80389394;
    }
    phi_r10 = 0U;
    if (phi_r27 == 0xC) {
        spF0 = lbl_8038938C;
        spF4 = lbl_8038938C;
        spF8 = lbl_8038944C;
    } else if (phi_r27 == 0xD) {
        spF0 = lbl_8038938C;
        spF4 = lbl_8038938C;
        spF8 = lbl_80389450;
        spC8 = 0;
        spCA = 0;
        spCC = 0;
    }
    if (((u32) (temp_r22 - 0x3D) <= 1U) || (temp_r22 == 0x3F)) {

    } else if ((((u32) (temp_r22 - 0x82) <= 2U) || (temp_r22 == 0x102) || (temp_r22 == 0x103)) && (arg5 != 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 0)) {
        sp108 = M2C_FIELD(&lbl_802133AC, s32 *, 0);
        sp10C = M2C_FIELD(&lbl_802133AC, s32 *, 4);
        sp110 = M2C_FIELD(&lbl_802133AC, s32 *, 8);
        sp114 = M2C_FIELD(&lbl_802133AC, s32 *, 0xC);
        sp118 = M2C_FIELD(&lbl_802133AC, s32 *, 0x10);
        phi_r9 = &sp108;
        phi_ctr = 5;
        phi_r11 = 0;
loop_30:
        if (temp_r22 == (s32) *phi_r9) {
            phi_r10 = 1U;
            phi_r22 = (u32) (M2C_FIELD(unksp10A, u8 ***, 0))[phi_r11];
        } else {
            temp_ctr = phi_ctr - 1;
            phi_r9 += 4;
            phi_ctr = temp_ctr;
            phi_r11 += 1;
            if (temp_ctr != 0) {
                goto loop_30;
            }
        }
    }
    switch (temp_r25) {                             /* irregular */
    case 0x2B:
        break;
    case 0x23D:
    case 0x240:
    case 0xE5:
        break;
    case 0x243:
        spF8 = lbl_80389454;
        break;
    }
    if (temp_r29 == 0x162F) {

    } else if (temp_r29 == 0x5B2) {

    }
    if (phi_r10 != 0U) {
        temp_r6 = arg1 * 0x28;
        temp_r27 = (s16) ((lbl_803893A4 * (f32) *((u8 *)&lbl_802A3050 + temp_r6)) / ((f32) M2C_FIELD(((u8 *)&lbl_802A3050 + temp_r6), s16 *, 0x24) / lbl_80389394));
        if ((s8) lbl_8038618C == 0) {
            fn_801EF254((u32) &lbl_802D2740, (u32) fn_800CA318, 0U, 8U, 0xAU);
            lbl_8038618C = 1;
        }
        phi_r7 = &lbl_802D2740;
        phi_r8 = &lbl_802D2790;
        phi_ctr_2 = 5;
        phi_r6 = 0;
loop_49:
        temp_r3_2 = M2C_FIELD(phi_r7, u32 **, 0);
        phi_r5 = 0U;
        if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(phi_r7, u32 *, 4))) {
            phi_r5 = 1U;
        }
        if ((phi_r5 != 0) && (phi_r22 == (u32) M2C_FIELD(phi_r8, u32 *, 0)) && ((s32) (u16) temp_r27 == (s32) M2C_FIELD(phi_r8, s32 *, 4))) {
            phi_r30 = (u8 *)&lbl_802D2740 + (phi_r6 * 8);
        } else {
            temp_r3_3 = M2C_FIELD(phi_r7, u32 **, 8);
            temp_r7 = (unsigned char *) (phi_r7 + 8);
            temp_r8 = (unsigned char *) (phi_r8 + 8);
            temp_r6_2 = phi_r6 + 1;
            phi_r5_2 = 0U;
            if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(temp_r7, u32 *, 4))) {
                phi_r5_2 = 1U;
            }
            if ((phi_r5_2 != 0) && (phi_r22 == (u32) M2C_FIELD(phi_r8, u32 *, 8)) && ((s32) (u16) temp_r27 == (s32) M2C_FIELD(temp_r8, s32 *, 4))) {
                phi_r30 = (u8 *)&lbl_802D2740 + (temp_r6_2 * 8);
            } else {
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r7 = (int *) (temp_r7 + 8);
                phi_r8 = (int *) (temp_r8 + 8);
                phi_ctr_2 = temp_ctr_2;
                phi_r6 = temp_r6_2 + 1;
                if (temp_ctr_2 == 0) {
                    if ((s8) lbl_80386194 == 0) {
                        lbl_80386190 = 0;
                        lbl_80386194 = 1;
                    }
                    phi_r8_2 = 0U;
loop_73:
                    temp_r3_4 = (u8 *)&lbl_802D2740 + (lbl_80386190 * 8);
                    temp_r4 = M2C_FIELD(temp_r3_4, u32 **, 0);
                    phi_r5_3 = 0U;
                    if ((temp_r4 != NULL) && ((u32) *temp_r4 == (u32) M2C_FIELD(temp_r3_4, u32 *, 4))) {
                        phi_r5_3 = 1U;
                    }
                    if (phi_r5_3 != 0) {
                        temp_r4_2 = (lbl_80386190 + 1) % 10;
                        lbl_80386190 = temp_r4_2;
                        if (phi_r8_2 == 0xAU) {
                            temp_r4_3 = (u8 *)&lbl_802D2740 + (temp_r4_2 * 8);
                            M2C_FIELD(temp_r4_3, s32 **, 0) = NULL;
                            temp_r3_5 = M2C_FIELD(temp_r4_3, s32 **, 0);
                            if (temp_r3_5 != NULL) {
                                phi_r3 = *temp_r3_5;
                            } else {
                                phi_r3 = -1;
                            }
                            M2C_FIELD(temp_r4_3, s32 *, 4) = phi_r3;
                        }
                        phi_r8_2 += 1;
                        goto loop_73;
                    }
                    temp_r5_2 = lbl_80386190 * 8;
                    *((u8 *)&lbl_802D2790 + temp_r5_2) = phi_r22;
                    M2C_FIELD(((u8 *)&lbl_802D2790 + temp_r5_2), s32 *, 4) = (s32) (u16) temp_r27;
                    phi_r30 = (u8 *)&lbl_802D2740 + temp_r5_2;
                } else {
                    goto loop_49;
                }
            }
        }
        phi_r22_5 = 1;
loop_141:
        temp_r3_6 = M2C_FIELD(phi_r30, u32 **, 0);
        temp_r5_3 = M2C_FIELD(phi_r30, u32 *, 4);
        spA8 = temp_r3_6;
        spAC = temp_r5_3;
        spC = lbl_8038936C;
        phi_r4 = 0U;
        phi_r3_2 = temp_r3_6;
        if ((temp_r3_6 != NULL) && ((u32) *temp_r3_6 == temp_r5_3)) {
            phi_r4 = 1U;
        }
        if (phi_r4 == 0) {
            phi_r3_3 = -1;
        } else {
            sp8 = spC;
            phi_r5_4 = 0U;
            if ((temp_r3_6 != NULL) && ((u32) *temp_r3_6 == spAC)) {
                phi_r5_4 = 1U;
            }
            if (phi_r5_4 != 0) {

            } else {
                phi_r3_2 = NULL;
            }
            phi_r3_3 = fn_800D3944(phi_r3_2, 0, 0, (s32) arg2, &sp8);
        }
        phi_r0 = phi_r3_3 == -1;
        if ((u8) (phi_r3_3 == -1) != 0) {
            phi_r0 = phi_r22_5 != 0;
        }
        if (phi_r0 != 0) {
            if (phi_r30 != NULL) {
                M2C_FIELD(phi_r30, u32 **, 0) = NULL;
                temp_r3_7 = M2C_FIELD(phi_r30, u32 **, 0);
                if (temp_r3_7 != NULL) {
                    phi_r0_2 = *temp_r3_7;
                } else {
                    phi_r0_2 = -1U;
                }
                M2C_FIELD(phi_r30, u32 *, 4) = phi_r0_2;
            }
            temp_r20 = lbl_80386178;
            if (temp_r20 != NULL) {
                temp_r21 = *((u8 *)&lbl_802D3FE0 + (phi_r22 * 2));
                temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r20, -1, 0x400);
                temp_r3_8 = temp_ret;
                phi_r22_2 = (u32 *) temp_r3_8;
                if (temp_r3_8 == 0) {
                    phi_r22_2 = NULL;
                } else {
                    fn_800D664C(temp_r3_8, lbl_803862B4 + (temp_r21 * 4), temp_r20 + 0x58, temp_r20 + 0x38, 1U, (*( f32 *)(void *)&(temp_ret)));
                    if ((u8) M2C_FIELD(temp_r3_8, u8 *, 0x1D6) == 0) {
                        if (temp_r3_8 != 0) {
                            fn_800D65BC(temp_r3_8);
                        }
                        phi_r22_2 = NULL;
                    }
                }
                if (phi_r22_2 != NULL) {
                    if (phi_r30 != NULL) {
                        M2C_FIELD(phi_r30, u32 **, 0) = phi_r22_2;
                        temp_r3_9 = M2C_FIELD(phi_r30, u32 **, 0);
                        if (temp_r3_9 != NULL) {
                            phi_r0_3 = *temp_r3_9;
                        } else {
                            phi_r0_3 = -1U;
                        }
                        M2C_FIELD(phi_r30, u32 *, 4) = phi_r0_3;
                    }
                    fn_800D56C4((u32) phi_r22_2);
                    M2C_FIELD(phi_r22_2, s32 **, 0x1AC) = (s32 *) lbl_80386178;
                    temp_r3_10 = M2C_FIELD(phi_r22_2, s32 **, 0x1AC);
                    if (temp_r3_10 != NULL) {
                        phi_r0_4 = *temp_r3_10;
                    } else {
                        phi_r0_4 = -1;
                    }
                    M2C_FIELD(phi_r22_2, s32 *, 0x1B0) = phi_r0_4;
                    fn_800D637C(phi_r22_2, NULL);
                    fn_800D631C(phi_r22_2, 0, 0);
                    fn_800D624C(phi_r22_2, ((s32)0));
                    if ((u32) lbl_8038617C != 0U) {
                        M2C_FIELD(phi_r22_2, u8 *, 0x46) = (u8) (M2C_FIELD(phi_r22_2, u8 *, 0x46) | 1);
                    }
                    if ((u32) lbl_80386180 != 0U) {
                        fn_800D5B34(phi_r22_2, 0);
                    }
                    fn_800D59A0(phi_r22_2, 1, ((s32)0), ((s32)0));
                    M2C_FIELD(phi_r22_2, u16 *, 0x44) = (u16) (M2C_FIELD(phi_r22_2, u16 *, 0x44) | 0x100);
                }
            }
            temp_r5_4 = M2C_FIELD(phi_r30, u32 **, 0);
            phi_r4_2 = 0U;
            phi_r5_5 = temp_r5_4;
            if ((temp_r5_4 != NULL) && ((u32) *temp_r5_4 == (u32) M2C_FIELD(phi_r30, u32 *, 4))) {
                phi_r4_2 = 1U;
            }
            if (phi_r4_2 != 0) {
                phi_r4_3 = 0U;
                if ((temp_r5_4 != NULL) && ((u32) *temp_r5_4 == (u32) M2C_FIELD(phi_r30, u32 *, 4))) {
                    phi_r4_3 = 1U;
                }
                if (phi_r4_3 != 0) {

                } else {
                    phi_r5_5 = NULL;
                }
                M2C_FIELD(phi_r5_5, s16 *, 0x4E) = temp_r27;
                temp_r3_11 = M2C_FIELD(phi_r30, u32 **, 0);
                temp_r5_5 = M2C_FIELD(phi_r30, u32 *, 4);
                spB0 = temp_r3_11;
                spB4 = temp_r5_5;
                phi_r4_4 = 0U;
                phi_r3_4 = temp_r3_11;
                if ((temp_r3_11 != NULL) && ((u32) *temp_r3_11 == temp_r5_5)) {
                    phi_r4_4 = 1U;
                }
                if (phi_r4_4 != 0) {
                    phi_r5_6 = 0U;
                    if ((temp_r3_11 != NULL) && ((u32) *temp_r3_11 == spB4)) {
                        phi_r5_6 = 1U;
                    }
                    if (phi_r5_6 != 0) {

                    } else {
                        phi_r3_4 = NULL;
                    }
                    phi_r3_5 = fn_800D3B44(phi_r3_4, 0x2C00);
                } else {
                    phi_r3_5 = 0;
                }
                if (phi_r3_5 == 0) {
                    temp_r3_12 = M2C_FIELD(phi_r30, u32 **, 0);
                    phi_r5_7 = 0U;
                    phi_r3_6 = (u32) temp_r3_12;
                    if ((temp_r3_12 != NULL) && ((u32) *temp_r3_12 == (u32) M2C_FIELD(phi_r30, u32 *, 4))) {
                        phi_r5_7 = 1U;
                    }
                    if (phi_r5_7 != 0) {
                        phi_r5_8 = 0U;
                        if ((temp_r3_12 != NULL) && ((u32) *temp_r3_12 == (u32) M2C_FIELD(phi_r30, u32 *, 4))) {
                            phi_r5_8 = 1U;
                        }
                        if (phi_r5_8 != 0) {

                        } else {
                            phi_r3_6 = 0U;
                        }
                        fn_800D65BC(phi_r3_6);
                    }
                    M2C_FIELD(phi_r30, u32 **, 0) = NULL;
                }
            }
            phi_r22_5 = 0;
            goto loop_141;
        }
    } else if ((s32) phi_r22 != 0) {
        temp_f24 = phi_f31 * phi_f30;
        spC0 = NULL;
        spFC = (f32) ((f64) spFC * (f64) temp_f24);
        sp100 = (f32) ((f64) sp100 * (f64) temp_f24);
        sp104 = (f32) ((f64) sp104 * (f64) temp_f24);
        spC4 = -1U;
        if (&spC0 != NULL) {
            spC0 = NULL;
            spC4 = -1U;
        }
        temp_r28 = lbl_80386178;
        if (temp_r28 != NULL) {
            temp_r21_2 = *((u8 *)&lbl_802D3FE0 + (phi_r22 * 2));
            temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r28, -1, 0x400);
            temp_r3_13 = temp_ret_2;
            phi_r22_3 = (u32 *) temp_r3_13;
            if (temp_r3_13 == 0) {
                phi_r22_3 = NULL;
            } else {
                fn_800D664C(temp_r3_13, lbl_803862B4 + (temp_r21_2 * 4), (u32) (temp_r28 + 0x58), (u32) (temp_r28 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret_2)));
                if ((u8) M2C_FIELD(temp_r3_13, u8 *, 0x1D6) == 0) {
                    if (temp_r3_13 != 0) {
                        fn_800D65BC(temp_r3_13);
                    }
                    phi_r22_3 = NULL;
                }
            }
            if (phi_r22_3 != NULL) {
                if (&spC0 != NULL) {
                    spC0 = phi_r22_3;
                    if (phi_r22_3 != NULL) {
                        phi_r0_5 = M2C_FIELD(phi_r22_3, u32 *, 0);
                    } else {
                        phi_r0_5 = -1U;
                    }
                    spC4 = phi_r0_5;
                }
                fn_800D56C4((u32) phi_r22_3);
                if (arg0 != 0) {
                    phi_r0_6 = (s32 *) arg0;
                } else {
                    phi_r0_6 = lbl_80386178;
                }
                M2C_FIELD(phi_r22_3, s32 **, 0x1AC) = phi_r0_6;
                temp_r3_14 = M2C_FIELD(phi_r22_3, s32 **, 0x1AC);
                if (temp_r3_14 != NULL) {
                    phi_r0_7 = *temp_r3_14;
                } else {
                    phi_r0_7 = -1;
                }
                M2C_FIELD(phi_r22_3, s32 *, 0x1B0) = phi_r0_7;
                fn_800D637C(phi_r22_3, &spFC);
                fn_800D631C(phi_r22_3, (s32) &spD0, 0);
                fn_800D624C(phi_r22_3, ((s32)0));
                if ((u32) lbl_8038617C != 0U) {
                    M2C_FIELD(phi_r22_3, u8 *, 0x46) = (u8) (M2C_FIELD(phi_r22_3, u8 *, 0x46) | 1);
                }
                if ((u32) lbl_80386180 != 0U) {
                    fn_800D5B34(phi_r22_3, 0);
                }
                fn_800D59A0(phi_r22_3, 1, ((s32)0), ((s32)0));
                M2C_FIELD(phi_r22_3, u16 *, 0x44) = (u16) (M2C_FIELD(phi_r22_3, u16 *, 0x44) | 0x100);
            }
        }
        phi_r4_5 = 0U;
        if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
            phi_r4_5 = 1U;
        }
        if (phi_r4_5 != 0) {
            spA0 = spC0;
            spA4 = spC4;
            phi_r3_7 = 0U;
            if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                phi_r3_7 = 1U;
            }
            if (phi_r3_7 != 0) {
                phi_r4_6 = 0U;
                if ((spA0 != NULL) && ((u32) *spA0 == spA4)) {
                    phi_r4_6 = 1U;
                }
                if (phi_r4_6 != 0) {
                    phi_r3_8 = spA0;
                } else {
                    phi_r3_8 = NULL;
                }
                fn_800D6560(phi_r3_8, (void *) arg2);
            }
            if (arg3 != 0) {
                sp98 = spC0;
                sp9C = spC4;
                phi_r3_9 = 0U;
                if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                    phi_r3_9 = 1U;
                }
                if (phi_r3_9 != 0) {
                    phi_r4_7 = 0U;
                    if ((sp98 != NULL) && ((u32) *sp98 == sp9C)) {
                        phi_r4_7 = 1U;
                    }
                    if (phi_r4_7 != 0) {
                        phi_r3_10 = (s32) sp98;
                    } else {
                        phi_r3_10 = 0;
                    }
                    fn_800D6470(phi_r3_10, (void *) arg3);
                }
            }
            sp90 = spC0;
            sp94 = spC4;
            phi_r3_11 = 0U;
            if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                phi_r3_11 = 1U;
            }
            if (phi_r3_11 != 0) {
                phi_r4_8 = 0U;
                if ((sp90 != NULL) && ((u32) *sp90 == sp94)) {
                    phi_r4_8 = 1U;
                }
                if (phi_r4_8 != 0) {
                    phi_r3_12 = sp90;
                } else {
                    phi_r3_12 = NULL;
                }
                fn_800D5B6C(phi_r3_12, (s32) phi_r4_8);
            }
            sp88 = spC0;
            sp8C = spC4;
            phi_r3_13 = 0U;
            if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                phi_r3_13 = 1U;
            }
            if (phi_r3_13 != 0) {
                phi_r4_9 = 0U;
                if ((sp88 != NULL) && ((u32) *sp88 == sp8C)) {
                    phi_r4_9 = 1U;
                }
                if (phi_r4_9 != 0) {
                    phi_r3_14 = sp88;
                } else {
                    phi_r3_14 = NULL;
                }
                fn_800D5B5C(phi_r3_14, (s32) phi_r4_9);
            }
            if (phi_f28 > lbl_803893D4) {
                sp80 = spC0;
                sp84 = spC4;
                phi_r3_15 = 0U;
                if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                    phi_r3_15 = 1U;
                }
                if (phi_r3_15 != 0) {
                    phi_r4_10 = 0U;
                    if ((sp80 != NULL) && ((u32) *sp80 == sp84)) {
                        phi_r4_10 = 1U;
                    }
                    if (phi_r4_10 != 0) {
                        phi_r3_16 = sp80;
                    } else {
                        phi_r3_16 = NULL;
                    }
                    fn_800D59A0(phi_r3_16, 0, (s32) spC0, ((s32)0));
                }
            }
            sp78 = spC0;
            sp7C = spC4;
            phi_r3_17 = 0U;
            if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                phi_r3_17 = 1U;
            }
            if (phi_r3_17 != 0) {
                phi_r4_11 = 0U;
                if ((sp78 != NULL) && ((u32) *sp78 == sp7C)) {
                    phi_r4_11 = 1U;
                }
                if (phi_r4_11 != 0) {
                    phi_r3_18 = sp78;
                } else {
                    phi_r3_18 = NULL;
                }
                fn_800D59A0(phi_r3_18, 1, (s32) spC0, ((s32)0));
            }
            sp70 = spC0;
            sp74 = spC4;
            phi_r3_19 = 0U;
            if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                phi_r3_19 = 1U;
            }
            if (phi_r3_19 != 0) {
                phi_r4_12 = 0U;
                if ((sp70 != NULL) && ((u32) *sp70 == sp74)) {
                    phi_r4_12 = 1U;
                }
                if (phi_r4_12 != 0) {
                    phi_r3_20 = sp70;
                } else {
                    phi_r3_20 = NULL;
                }
                fn_800D5D08(phi_r3_20, phi_r23, 1, 0);
            }
            if (temp_r29 != 0) {
                sp68 = spC0;
                sp6C = spC4;
                phi_r3_21 = 0U;
                if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                    phi_r3_21 = 1U;
                }
                if (phi_r3_21 != 0) {
                    phi_r4_13 = 0U;
                    if ((sp68 != NULL) && ((u32) *sp68 == sp6C)) {
                        phi_r4_13 = 1U;
                    }
                    if (phi_r4_13 != 0) {
                        phi_r3_22 = sp68;
                    } else {
                        phi_r3_22 = NULL;
                    }
                    if ((u16) **M2C_FIELD(phi_r3_22, u16 ***, 0x38) == 0x2A5) {
                        phi_r4_14 = 0U;
                        if ((sp68 != NULL) && ((u32) *sp68 == sp6C)) {
                            phi_r4_14 = 1U;
                        }
                        if (phi_r4_14 != 0) {
                            phi_r3_23 = sp68;
                        } else {
                            phi_r3_23 = NULL;
                        }
                        if ((s32) M2C_FIELD(phi_r3_23, u8 *, 0x1D6) > 0) {
                            phi_r4_15 = 0U;
                            if ((sp68 != NULL) && ((u32) *sp68 == sp6C)) {
                                phi_r4_15 = 1U;
                            }
                            if (phi_r4_15 != 0) {
                                phi_r3_24 = sp68;
                            } else {
                                phi_r3_24 = NULL;
                            }
                            fn_800D8FC8(M2C_FIELD(phi_r3_24, void **, 0x1D8), (s32) temp_r29, (s32) spC0);
                        }
                    }
                }
            }
            if (phi_r27 == 0x36) {
                sp10 = spC0;
                sp14 = spC4;
                phi_r3_25 = 0U;
                if ((spC0 != NULL) && ((u32) *spC0 == spC4)) {
                    phi_r3_25 = 1U;
                }
                if (phi_r3_25 != 0) {
                    spD8 = lbl_8038938C;
                    spDC = lbl_8038938C;
                    spE0 = lbl_80389460;
                    spE4 = lbl_8038938C;
                    spE8 = lbl_8038938C;
                    spEC = lbl_8038938C;
                    phi_r4_16 = 0U;
                    if ((sp10 != NULL) && ((u32) *sp10 == sp14)) {
                        phi_r4_16 = 1U;
                    }
                    if (phi_r4_16 != 0) {
                        phi_r3_26 = sp10;
                    } else {
                        phi_r3_26 = NULL;
                    }
                    fn_800D5B94(phi_r3_26, &spD8, &spE4);
                }
            }
        }
    }
    if (temp_r25 != 0) {
        temp_f24_2 = phi_f31 * phi_f30;
        spB8 = NULL;
        spF0 = (f32) ((f64) spF0 * (f64) temp_f24_2);
        spF4 = (f32) ((f64) spF4 * (f64) temp_f24_2);
        spF8 = (f32) ((f64) spF8 * (f64) temp_f24_2);
        spBC = -1U;
        if (&spB8 != NULL) {
            spB8 = NULL;
            spBC = -1U;
        }
        temp_r20_2 = lbl_80386178;
        if (temp_r20_2 != NULL) {
            temp_r21_3 = *((u8 *)&lbl_802D3FE0 + (temp_r25 * 2));
            temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r20_2, -1, 0x400);
            temp_r3_15 = temp_ret_3;
            phi_r22_4 = (u32 *) temp_r3_15;
            if (temp_r3_15 == 0) {
                phi_r22_4 = NULL;
            } else {
                fn_800D664C(temp_r3_15, lbl_803862B4 + (temp_r21_3 * 4), (u32) (temp_r20_2 + 0x58), (u32) (temp_r20_2 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret_3)));
                if ((u8) M2C_FIELD(temp_r3_15, u8 *, 0x1D6) == 0) {
                    if (temp_r3_15 != 0) {
                        fn_800D65BC(temp_r3_15);
                    }
                    phi_r22_4 = NULL;
                }
            }
            if (phi_r22_4 != NULL) {
                if (&spB8 != NULL) {
                    spB8 = phi_r22_4;
                    if (phi_r22_4 != NULL) {
                        phi_r0_8 = M2C_FIELD(phi_r22_4, u32 *, 0);
                    } else {
                        phi_r0_8 = -1U;
                    }
                    spBC = phi_r0_8;
                }
                fn_800D56C4((u32) phi_r22_4);
                if (arg0 != 0) {
                    phi_r0_9 = (s32 *) arg0;
                } else {
                    phi_r0_9 = lbl_80386178;
                }
                M2C_FIELD(phi_r22_4, s32 **, 0x1AC) = phi_r0_9;
                temp_r3_16 = M2C_FIELD(phi_r22_4, s32 **, 0x1AC);
                if (temp_r3_16 != NULL) {
                    phi_r0_10 = *temp_r3_16;
                } else {
                    phi_r0_10 = -1;
                }
                M2C_FIELD(phi_r22_4, s32 *, 0x1B0) = phi_r0_10;
                fn_800D637C(phi_r22_4, &spF0);
                fn_800D631C(phi_r22_4, (s32) &spC8, 0);
                fn_800D624C(phi_r22_4, ((s32)0));
                if ((u32) lbl_8038617C != 0U) {
                    M2C_FIELD(phi_r22_4, u8 *, 0x46) = (u8) (M2C_FIELD(phi_r22_4, u8 *, 0x46) | 1);
                }
                if ((u32) lbl_80386180 != 0U) {
                    fn_800D5B34(phi_r22_4, 0);
                }
                fn_800D59A0(phi_r22_4, 1, ((s32)0), ((s32)0));
                M2C_FIELD(phi_r22_4, u16 *, 0x44) = (u16) (M2C_FIELD(phi_r22_4, u16 *, 0x44) | 0x100);
            }
        }
        phi_r4_17 = 0U;
        if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
            phi_r4_17 = 1U;
        }
        if (phi_r4_17 != 0) {
            sp60 = spB8;
            sp64 = spBC;
            phi_r3_27 = 0U;
            if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                phi_r3_27 = 1U;
            }
            if (phi_r3_27 != 0) {
                phi_r4_18 = 0U;
                if ((sp60 != NULL) && ((u32) *sp60 == sp64)) {
                    phi_r4_18 = 1U;
                }
                if (phi_r4_18 != 0) {
                    phi_r3_28 = sp60;
                } else {
                    phi_r3_28 = NULL;
                }
                fn_800D6560(phi_r3_28, (void *) arg2);
            }
            if (arg3 != 0) {
                sp58 = spB8;
                sp5C = spBC;
                phi_r3_29 = 0U;
                if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                    phi_r3_29 = 1U;
                }
                if (phi_r3_29 != 0) {
                    phi_r4_19 = 0U;
                    if ((sp58 != NULL) && ((u32) *sp58 == sp5C)) {
                        phi_r4_19 = 1U;
                    }
                    if (phi_r4_19 != 0) {
                        phi_r3_30 = (s32) sp58;
                    } else {
                        phi_r3_30 = 0;
                    }
                    fn_800D6470(phi_r3_30, (void *) arg3);
                }
            }
            sp50 = spB8;
            sp54 = spBC;
            phi_r3_31 = 0U;
            if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                phi_r3_31 = 1U;
            }
            if (phi_r3_31 != 0) {
                phi_r4_20 = 0U;
                if ((sp50 != NULL) && ((u32) *sp50 == sp54)) {
                    phi_r4_20 = 1U;
                }
                if (phi_r4_20 != 0) {
                    phi_r3_32 = sp50;
                } else {
                    phi_r3_32 = NULL;
                }
                fn_800D5B6C(phi_r3_32, (s32) phi_r4_20);
            }
            sp48 = spB8;
            sp4C = spBC;
            phi_r3_33 = 0U;
            if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                phi_r3_33 = 1U;
            }
            if (phi_r3_33 != 0) {
                phi_r4_21 = 0U;
                if ((sp48 != NULL) && ((u32) *sp48 == sp4C)) {
                    phi_r4_21 = 1U;
                }
                if (phi_r4_21 != 0) {
                    phi_r3_34 = sp48;
                } else {
                    phi_r3_34 = NULL;
                }
                fn_800D5B5C(phi_r3_34, (s32) phi_r4_21);
            }
            if (phi_f28 > lbl_803893D4) {
                sp40 = spB8;
                sp44 = spBC;
                phi_r3_35 = 0U;
                if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                    phi_r3_35 = 1U;
                }
                if (phi_r3_35 != 0) {
                    phi_r4_22 = 0U;
                    if ((sp40 != NULL) && ((u32) *sp40 == sp44)) {
                        phi_r4_22 = 1U;
                    }
                    if (phi_r4_22 != 0) {
                        phi_r3_36 = sp40;
                    } else {
                        phi_r3_36 = NULL;
                    }
                    fn_800D59A0(phi_r3_36, 0, (s32) spB8, ((s32)0));
                }
            }
            sp38 = spB8;
            sp3C = spBC;
            phi_r3_37 = 0U;
            if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                phi_r3_37 = 1U;
            }
            if (phi_r3_37 != 0) {
                phi_r4_23 = 0U;
                if ((sp38 != NULL) && ((u32) *sp38 == sp3C)) {
                    phi_r4_23 = 1U;
                }
                if (phi_r4_23 != 0) {
                    phi_r3_38 = sp38;
                } else {
                    phi_r3_38 = NULL;
                }
                fn_800D59A0(phi_r3_38, 1, (s32) spB8, ((s32)0));
            }
            sp30 = spB8;
            sp34 = spBC;
            phi_r3_39 = 0U;
            if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                phi_r3_39 = 1U;
            }
            if (phi_r3_39 != 0) {
                phi_r4_24 = 0U;
                if ((sp30 != NULL) && ((u32) *sp30 == sp34)) {
                    phi_r4_24 = 1U;
                }
                if (phi_r4_24 != 0) {
                    phi_r3_40 = sp30;
                } else {
                    phi_r3_40 = NULL;
                }
                fn_800D5D08(phi_r3_40, phi_r23, 1, 0);
            }
            sp28 = spB8;
            sp2C = spBC;
            phi_r3_41 = 0U;
            if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                phi_r3_41 = 1U;
            }
            if (phi_r3_41 != 0) {
                phi_r4_25 = 0U;
                if ((sp28 != NULL) && ((u32) *sp28 == sp2C)) {
                    phi_r4_25 = 1U;
                }
                if (phi_r4_25 != 0) {
                    phi_r3_42 = sp28;
                } else {
                    phi_r3_42 = NULL;
                }
                fn_800D5B34(phi_r3_42, 0);
            }
            sp20 = spB8;
            sp24 = spBC;
            phi_r3_43 = 0U;
            if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                phi_r3_43 = 1U;
            }
            if (phi_r3_43 != 0) {
                phi_r4_26 = 0U;
                if ((sp20 != NULL) && ((u32) *sp20 == sp24)) {
                    phi_r4_26 = 1U;
                }
                if (phi_r4_26 != 0) {
                    phi_r3_44 = sp20;
                } else {
                    phi_r3_44 = NULL;
                }
                fn_800D58B8(phi_r3_44, 1, -1);
            }
            if ((temp_r25 == 0x246) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 2)) {
                sp18 = spB8;
                sp1C = spBC;
                phi_r3_45 = 0U;
                if ((spB8 != NULL) && ((u32) *spB8 == spBC)) {
                    phi_r3_45 = 1U;
                }
                if (phi_r3_45 != 0) {
                    phi_r4_27 = 0U;
                    if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
                        phi_r4_27 = 1U;
                    }
                    if (phi_r4_27 != 0) {
                        phi_r3_46 = sp18;
                    } else {
                        phi_r3_46 = NULL;
                    }
                    fn_800D5B5C(phi_r3_46, (s32) phi_r4_27);
                }
            }
        }
    }
}
