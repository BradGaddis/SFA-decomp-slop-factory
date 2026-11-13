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
extern f32 lbl_80389394;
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
    u32 *spC0;                                      /* compiler-managed */
    u32 spBC;
    u32 *spB8;                                      /* compiler-managed */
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
    M2C_UNK *var_r7;
    M2C_UNK *var_r8;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 var_f28;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r25;
    s16 temp_r27;
    s32 temp_r29;
    s16 var_r22;
    s16 var_r27;
    s32 *temp_r20;
    s32 *temp_r20_2;
    s32 *temp_r28;
    s32 *temp_r3_5;
    s32 *temp_r3_9;
    s32 *var_r9;
    s32 temp_r0;
    s32 temp_r4_2;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r0_10;
    s32 var_r0_4;
    s32 var_r0_7;
    s32 var_r11;
    s32 var_r22_2;
    s32 var_r3;
    s32 var_r3_3;
    s32 var_r6;
    u16 temp_r21;
    u16 temp_r21_2;
    u16 temp_r21_3;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r3_6;
    u32 *temp_r3_8;
    u32 *temp_r4;
    u32 *var_r3_10;
    u32 *var_r3_12;
    u32 *var_r3_14;
    u32 *var_r3_16;
    u32 *var_r3_18;
    u32 *var_r3_20;
    u32 *var_r3_22;
    u32 *var_r3_23;
    u32 *var_r3_24;
    u32 *var_r3_26;
    u32 *var_r3_28;
    u32 *var_r3_2;
    u32 *var_r3_30;
    u32 *var_r3_32;
    u32 *var_r3_34;
    u32 *var_r3_36;
    u32 *var_r3_38;
    u32 *var_r3_40;
    u32 *var_r3_42;
    u32 *var_r3_44;
    u32 *var_r3_46;
    u32 *var_r3_4;
    u32 *var_r3_6;
    u32 *var_r3_8;
    u32 *var_r5_5;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_7;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r0_2;
    u32 var_r0_3;
    u32 var_r0_5;
    u32 var_r0_6;
    u32 var_r0_8;
    u32 var_r0_9;
    u32 var_r10;
    u32 var_r22_3;
    u32 var_r22_4;
    u32 var_r22_5;
    u32 var_r23;
    u32 var_r3_5;
    u32 var_r8_2;
    u8 temp_r3;
    u8 var_r0;
    u8 var_r3_11;
    u8 var_r3_13;
    u8 var_r3_15;
    u8 var_r3_17;
    u8 var_r3_19;
    u8 var_r3_21;
    u8 var_r3_25;
    u8 var_r3_27;
    u8 var_r3_29;
    u8 var_r3_31;
    u8 var_r3_33;
    u8 var_r3_35;
    u8 var_r3_37;
    u8 var_r3_39;
    u8 var_r3_41;
    u8 var_r3_43;
    u8 var_r3_45;
    u8 var_r3_7;
    u8 var_r3_9;
    u8 var_r4;
    u8 var_r4_10;
    u8 var_r4_11;
    u8 var_r4_12;
    u8 var_r4_13;
    u8 var_r4_14;
    u8 var_r4_15;
    u8 var_r4_16;
    u8 var_r4_17;
    u8 var_r4_18;
    u8 var_r4_19;
    u8 var_r4_20;
    u8 var_r4_21;
    u8 var_r4_22;
    u8 var_r4_23;
    u8 var_r4_24;
    u8 var_r4_25;
    u8 var_r4_26;
    u8 var_r4_27;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u8 var_r4_5;
    u8 var_r4_6;
    u8 var_r4_7;
    u8 var_r4_8;
    u8 var_r4_9;
    u8 var_r5;
    u8 var_r5_2;
    u8 var_r5_3;
    u8 var_r5_4;
    u8 var_r5_6;
    u8 var_r5_7;
    u8 var_r5_8;
    u8 *temp_r3_4;
    u8 *temp_r4_3;
    u8 *temp_r5;
    u8 *temp_r7;
    u8 *temp_r8;
    u8 *var_r30;

    var_r23 = arg4;
    if (arg5 != 0) {
        var_r27 = M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 0x22);
    } else {
        var_r27 = (s16) arg1;
    }
    if (arg5 != 0) {
        var_f31 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (arg1 * 0x28)), s16 *, 0x24) / lbl_80389394;
    } else {
        *((s32 *) &var_f31) = lbl_803893D4;
    }
    if (var_r23 == 0) {
        var_r23 = (u32) &lbl_80212970;
    }
    M2C_STRUCT_COPY((s32) &sp118 + 4, (s32) (&lbl_802131CC - 4) + 4, 0x1E0);
    temp_r5 = (unsigned char *) (&sp11C + (var_r27 * 8));
    temp_r3 = M2C_FIELD(temp_r5, u8 *, 6);
    var_r22 = M2C_FIELD(temp_r5, s16 *, 0);
    temp_r25 = M2C_FIELD(temp_r5, s16 *, 2);
    if (temp_r3 != 0) {
        var_f30 = (f32) temp_r3 / lbl_80389394;
    } else {
        *((s32 *) &var_f30) = lbl_803893D4;
    }
    if ((u8) M2C_FIELD(temp_r5, u8 *, 7) != 0) {

    }
    *((s32 *) &spFC) = lbl_8038938C;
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
        var_f28 = lbl_80389448 * ((f32) M2C_FIELD(((u8 *)&lbl_802A3050 + temp_r0), s16 *, 2) / (f32) *((u8 *)&lbl_802A3050 + temp_r0));
    } else {
        var_f28 = lbl_80389394;
    }
    var_r10 = 0U;
    if (var_r27 == 0xC) {
        spF0 = lbl_8038938C;
        spF4 = lbl_8038938C;
        spF8 = lbl_8038944C;
    } else if (var_r27 == 0xD) {
        spF0 = lbl_8038938C;
        spF4 = lbl_8038938C;
        spF8 = lbl_80389450;
        spC8 = 0;
        spCA = 0;
        spCC = 0;
    }
    if (((u32) (var_r22 - 0x3D) <= 1U) || (var_r22 == 0x3F)) {

    } else if ((((u32) (var_r22 - 0x82) <= 2U) || (var_r22 == 0x102) || (var_r22 == 0x103)) && (arg5 != 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 0)) {
        var_r9 = &sp108;
        var_r11 = 0;
        sp108 = M2C_FIELD(&lbl_802133AC, s32 *, 0);
        sp10C = M2C_FIELD(&lbl_802133AC, s32 *, 4);
        sp110 = M2C_FIELD(&lbl_802133AC, s32 *, 8);
        sp114 = M2C_FIELD(&lbl_802133AC, s32 *, 0xC);
        sp118 = M2C_FIELD(&lbl_802133AC, s32 *, 0x10);
        var_ctr = 5;
loop_30:
        if (var_r22 == (s32) *var_r9) {
            var_r22 = (s16) (M2C_FIELD(unksp10A, u8 ***, 0))[var_r11];
            var_r10 = 1U;
        } else {
            var_r9 += 4;
            var_r11 += 1;
            var_ctr -= 1;
            if (var_ctr != 0) {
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
    if (var_r10 != 0U) {
        temp_r6 = arg1 * 0x28;
        temp_r27 = (s16) ((lbl_803893A4 * (f32) *((u8 *)&lbl_802A3050 + temp_r6)) / ((f32) M2C_FIELD(((u8 *)&lbl_802A3050 + temp_r6), s16 *, 0x24) / lbl_80389394));
        if ((s8) lbl_8038618C == 0) {
            fn_801EF254((u32) &lbl_802D2740, (u32) fn_800CA318, 0U, 8U, 0xAU);
            lbl_8038618C = 1;
        }
        var_r7 = &lbl_802D2740;
        var_r8 = &lbl_802D2790;
        var_r6 = 0;
        var_ctr_2 = 5;
loop_49:
        temp_r3_2 = M2C_FIELD(var_r7, u32 **, 0);
        var_r5 = 0;
        if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(var_r7, u32 *, 4))) {
            var_r5 = 1;
        }
        if ((var_r5 != 0) && ((u32) var_r22 == (u32) M2C_FIELD(var_r8, u32 *, 0)) && ((s32) (u16) temp_r27 == (s32) M2C_FIELD(var_r8, s32 *, 4))) {
            var_r30 = (u8 *)&lbl_802D2740 + (var_r6 * 8);
        } else {
            temp_r3_3 = M2C_FIELD(var_r7, u32 **, 8);
            temp_r7 = (unsigned char *) (var_r7 + 8);
            var_r5_2 = 0;
            temp_r8 = (unsigned char *) (var_r8 + 8);
            temp_r6_2 = var_r6 + 1;
            if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(temp_r7, u32 *, 4))) {
                var_r5_2 = 1;
            }
            if ((var_r5_2 != 0) && ((u32) var_r22 == (u32) M2C_FIELD(var_r8, u32 *, 8)) && ((s32) (u16) temp_r27 == (s32) M2C_FIELD(temp_r8, s32 *, 4))) {
                var_r30 = (u8 *)&lbl_802D2740 + (temp_r6_2 * 8);
            } else {
                var_r7 = (int *) (temp_r7 + 8);
                var_r8 = (int *) (temp_r8 + 8);
                var_r6 = temp_r6_2 + 1;
                var_ctr_2 -= 1;
                if (var_ctr_2 == 0) {
                    if ((s8) lbl_80386194 == 0) {
                        lbl_80386190 = 0;
                        lbl_80386194 = 1;
                    }
                    var_r8_2 = 0U;
loop_73:
                    var_r5_3 = 0;
                    temp_r3_4 = (u8 *)&lbl_802D2740 + (lbl_80386190 * 8);
                    temp_r4 = M2C_FIELD(temp_r3_4, u32 **, 0);
                    if ((temp_r4 != NULL) && ((u32) *temp_r4 == (u32) M2C_FIELD(temp_r3_4, u32 *, 4))) {
                        var_r5_3 = 1;
                    }
                    if (var_r5_3 != 0) {
                        temp_r4_2 = (lbl_80386190 + 1) % 10;
                        lbl_80386190 = temp_r4_2;
                        if (var_r8_2 == 0xAU) {
                            temp_r4_3 = (u8 *)&lbl_802D2740 + (temp_r4_2 * 8);
                            M2C_FIELD(temp_r4_3, s32 **, 0) = NULL;
                            temp_r3_5 = M2C_FIELD(temp_r4_3, s32 **, 0);
                            if (temp_r3_5 != NULL) {
                                var_r3 = *temp_r3_5;
                            } else {
                                var_r3 = -1;
                            }
                            M2C_FIELD(temp_r4_3, s32 *, 4) = var_r3;
                        }
                        var_r8_2 += 1;
                        goto loop_73;
                    }
                    temp_r5_2 = lbl_80386190 * 8;
                    *((u8 *)&lbl_802D2790 + temp_r5_2) = (s32) var_r22;
                    var_r30 = (u8 *)&lbl_802D2740 + temp_r5_2;
                    M2C_FIELD(((u8 *)&lbl_802D2790 + temp_r5_2), s32 *, 4) = (s32) (u16) temp_r27;
                } else {
                    goto loop_49;
                }
            }
        }
        var_r22_2 = 1;
loop_141:
        var_r3_2 = M2C_FIELD(var_r30, u32 **, 0);
        var_r4 = 0;
        temp_r5_3 = M2C_FIELD(var_r30, u32 *, 4);
        spA8 = var_r3_2;
        spAC = temp_r5_3;
        spC = lbl_8038936C;
        if ((var_r3_2 != NULL) && ((u32) *var_r3_2 == temp_r5_3)) {
            var_r4 = 1;
        }
        if (var_r4 == 0) {
            var_r3_3 = -1;
        } else {
            var_r5_4 = 0;
            sp8 = spC;
            if ((var_r3_2 != NULL) && ((u32) *var_r3_2 == spAC)) {
                var_r5_4 = 1;
            }
            if (var_r5_4 != 0) {

            } else {
                var_r3_2 = NULL;
            }
            var_r3_3 = fn_800D3944(var_r3_2, 0, 0, (s32) arg2, &sp8);
        }
        var_r0 = var_r3_3 == -1;
        if ((u8) (var_r3_3 == -1) != 0) {
            var_r0 = var_r22_2 != 0;
        }
        if (var_r0 != 0) {
            if (var_r30 != NULL) {
                M2C_FIELD(var_r30, u32 **, 0) = NULL;
                temp_r3_6 = M2C_FIELD(var_r30, u32 **, 0);
                if (temp_r3_6 != NULL) {
                    var_r0_2 = *temp_r3_6;
                } else {
                    var_r0_2 = -1U;
                }
                M2C_FIELD(var_r30, u32 *, 4) = var_r0_2;
            }
            temp_r20 = lbl_80386178;
            if (temp_r20 != NULL) {
                temp_r21 = *((u8 *)&lbl_802D3FE0 + (var_r22 * 2));
                temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r20, -1, 0x400);
                temp_r3_7 = temp_ret;
                var_r22_3 = temp_r3_7;
                if (var_r22_3 == 0) {
                    var_r22_3 = 0;
                } else {
                    fn_800D664C(temp_r3_7, lbl_803862B4 + (temp_r21 * 4), (u32) (temp_r20 + 0x58), (u32) (temp_r20 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret)));
                    if ((u8) M2C_FIELD(var_r22_3, u8 *, 0x1D6) == 0) {
                        if (var_r22_3 != 0) {
                            fn_800D65BC(var_r22_3);
                        }
                        var_r22_3 = 0;
                    }
                }
                if (var_r22_3 != 0) {
                    if (var_r30 != NULL) {
                        M2C_FIELD(var_r30, u32 **, 0) = (u32 *) var_r22_3;
                        temp_r3_8 = M2C_FIELD(var_r30, u32 **, 0);
                        if (temp_r3_8 != NULL) {
                            var_r0_3 = *temp_r3_8;
                        } else {
                            var_r0_3 = -1U;
                        }
                        M2C_FIELD(var_r30, u32 *, 4) = var_r0_3;
                    }
                    fn_800D56C4(var_r22_3);
                    M2C_FIELD(var_r22_3, s32 **, 0x1AC) = (s32 *) lbl_80386178;
                    temp_r3_9 = M2C_FIELD(var_r22_3, s32 **, 0x1AC);
                    if (temp_r3_9 != NULL) {
                        var_r0_4 = *temp_r3_9;
                    } else {
                        var_r0_4 = -1;
                    }
                    M2C_FIELD(var_r22_3, s32 *, 0x1B0) = var_r0_4;
                    fn_800D637C((void *) var_r22_3, NULL);
                    fn_800D631C((void *) var_r22_3, 0, 0);
                    fn_800D624C((void *) var_r22_3, ((s32)0));
                    if ((u32) lbl_8038617C != 0U) {
                        M2C_FIELD(var_r22_3, u8 *, 0x46) = (u8) (M2C_FIELD(var_r22_3, u8 *, 0x46) | 1);
                    }
                    if ((u32) lbl_80386180 != 0U) {
                        fn_800D5B34((void *) var_r22_3, 0);
                    }
                    fn_800D59A0((void *) var_r22_3, 1, ((s32)0), ((s32)0));
                    M2C_FIELD(var_r22_3, u16 *, 0x44) = (u16) (M2C_FIELD(var_r22_3, u16 *, 0x44) | 0x100);
                }
            }
            var_r5_5 = M2C_FIELD(var_r30, u32 **, 0);
            var_r4_2 = 0;
            if ((var_r5_5 != NULL) && ((u32) *var_r5_5 == (u32) M2C_FIELD(var_r30, u32 *, 4))) {
                var_r4_2 = 1;
            }
            if (var_r4_2 != 0) {
                var_r4_3 = 0;
                if ((var_r5_5 != NULL) && ((u32) *var_r5_5 == (u32) M2C_FIELD(var_r30, u32 *, 4))) {
                    var_r4_3 = 1;
                }
                if (var_r4_3 != 0) {

                } else {
                    var_r5_5 = NULL;
                }
                M2C_FIELD(var_r5_5, s16 *, 0x4E) = temp_r27;
                var_r4_4 = 0;
                var_r3_4 = M2C_FIELD(var_r30, u32 **, 0);
                temp_r5_4 = M2C_FIELD(var_r30, u32 *, 4);
                spB0 = var_r3_4;
                spB4 = temp_r5_4;
                if ((var_r3_4 != NULL) && ((u32) *var_r3_4 == temp_r5_4)) {
                    var_r4_4 = 1;
                }
                if (var_r4_4 != 0) {
                    var_r5_6 = 0;
                    if ((var_r3_4 != NULL) && ((u32) *var_r3_4 == spB4)) {
                        var_r5_6 = 1;
                    }
                    if (var_r5_6 != 0) {

                    } else {
                        var_r3_4 = NULL;
                    }
                    var_r3_5 = fn_800D3B44(var_r3_4, 0x2C00);
                } else {
                    var_r3_5 = 0;
                }
                if ((s32) !var_r3_5) {
                    var_r3_6 = M2C_FIELD(var_r30, u32 **, 0);
                    var_r5_7 = 0;
                    if ((var_r3_6 != NULL) && ((u32) *var_r3_6 == (u32) M2C_FIELD(var_r30, u32 *, 4))) {
                        var_r5_7 = 1;
                    }
                    if (var_r5_7 != 0) {
                        var_r5_8 = 0;
                        if ((var_r3_6 != NULL) && ((u32) *var_r3_6 == (u32) M2C_FIELD(var_r30, u32 *, 4))) {
                            var_r5_8 = 1;
                        }
                        if (var_r5_8 != 0) {

                        } else {
                            var_r3_6 = NULL;
                        }
                        fn_800D65BC((u32) var_r3_6);
                    }
                    M2C_FIELD(var_r30, u32 **, 0) = NULL;
                }
            }
            var_r22_2 = 0;
            goto loop_141;
        }
    } else if (var_r22 != 0) {
        temp_f24 = var_f31 * var_f30;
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
            temp_r21_2 = *((u8 *)&lbl_802D3FE0 + (var_r22 * 2));
            temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r28, -1, 0x400);
            temp_r3_10 = temp_ret_2;
            var_r22_4 = temp_r3_10;
            if (var_r22_4 == 0) {
                var_r22_4 = 0;
            } else {
                fn_800D664C(temp_r3_10, lbl_803862B4 + (temp_r21_2 * 4), (u32) (temp_r28 + 0x58), (u32) (temp_r28 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret_2)));
                if ((u8) M2C_FIELD(var_r22_4, u8 *, 0x1D6) == 0) {
                    if (var_r22_4 != 0) {
                        fn_800D65BC(var_r22_4);
                    }
                    var_r22_4 = 0;
                }
            }
            if (var_r22_4 != 0) {
                if (&spC0 != NULL) {
                    spC0 = (unsigned int *) (var_r22_4);
                    if (var_r22_4 != 0) {
                        var_r0_5 = M2C_FIELD(var_r22_4, u32 *, 0);
                    } else {
                        var_r0_5 = -1U;
                    }
                    spC4 = var_r0_5;
                }
                fn_800D56C4(var_r22_4);
                if (arg0 != 0) {
                    var_r0_6 = arg0;
                } else {
                    var_r0_6 = (u32) lbl_80386178;
                }
                M2C_FIELD(var_r22_4, u32 *, 0x1AC) = var_r0_6;
                temp_r3_11 = M2C_FIELD(var_r22_4, u32 *, 0x1AC);
                if (temp_r3_11 != 0) {
                    var_r0_7 = M2C_FIELD(temp_r3_11, M2C_UNK *, 0);
                } else {
                    var_r0_7 = -1;
                }
                M2C_FIELD(var_r22_4, s32 *, 0x1B0) = var_r0_7;
                fn_800D637C((void *) var_r22_4, &spFC);
                fn_800D631C((void *) var_r22_4, (s32) &spD0, 0);
                fn_800D624C((void *) var_r22_4, ((s32)0));
                if ((u32) lbl_8038617C != 0U) {
                    M2C_FIELD(var_r22_4, u8 *, 0x46) = (u8) (M2C_FIELD(var_r22_4, u8 *, 0x46) | 1);
                }
                if ((u32) lbl_80386180 != 0U) {
                    fn_800D5B34((void *) var_r22_4, 0);
                }
                fn_800D59A0((void *) var_r22_4, 1, ((s32)0), ((s32)0));
                M2C_FIELD(var_r22_4, u16 *, 0x44) = (u16) (M2C_FIELD(var_r22_4, u16 *, 0x44) | 0x100);
            }
        }
        var_r4_5 = 0;
        if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
            var_r4_5 = 1;
        }
        if (var_r4_5 != 0) {
            var_r3_7 = 0;
            spA0 = (u32 *) spC0;
            spA4 = spC4;
            if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
                var_r3_7 = 1;
            }
            if (var_r3_7 != 0) {
                var_r4_6 = 0;
                if ((spA0 != NULL) && ((u32) *spA0 == spA4)) {
                    var_r4_6 = 1;
                }
                if (var_r4_6 != 0) {
                    var_r3_8 = spA0;
                } else {
                    var_r3_8 = NULL;
                }
                fn_800D6560(var_r3_8, (void *) arg2);
            }
            if (arg3 != 0) {
                var_r3_9 = 0;
                sp98 = (u32 *) spC0;
                sp9C = spC4;
                if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
                    var_r3_9 = 1;
                }
                if (var_r3_9 != 0) {
                    var_r4_7 = 0;
                    if ((sp98 != NULL) && ((u32) *sp98 == sp9C)) {
                        var_r4_7 = 1;
                    }
                    if (var_r4_7 != 0) {
                        var_r3_10 = sp98;
                    } else {
                        var_r3_10 = NULL;
                    }
                    fn_800D6470((s32) var_r3_10, (void *) arg3);
                }
            }
            var_r3_11 = 0;
            sp90 = (u32 *) spC0;
            sp94 = spC4;
            if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
                var_r3_11 = 1;
            }
            if (var_r3_11 != 0) {
                var_r4_8 = 0;
                if ((sp90 != NULL) && ((u32) *sp90 == sp94)) {
                    var_r4_8 = 1;
                }
                if (var_r4_8 != 0) {
                    var_r3_12 = sp90;
                } else {
                    var_r3_12 = NULL;
                }
                fn_800D5B6C(var_r3_12, (s32) var_r4_8);
            }
            var_r3_13 = 0;
            sp88 = (u32 *) spC0;
            sp8C = spC4;
            if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
                var_r3_13 = 1;
            }
            if (var_r3_13 != 0) {
                var_r4_9 = 0;
                if ((sp88 != NULL) && ((u32) *sp88 == sp8C)) {
                    var_r4_9 = 1;
                }
                if (var_r4_9 != 0) {
                    var_r3_14 = sp88;
                } else {
                    var_r3_14 = NULL;
                }
                fn_800D5B5C(var_r3_14, (s32) var_r4_9);
            }
            if (var_f28 > lbl_803893D4) {
                var_r3_15 = 0;
                sp80 = (u32 *) spC0;
                sp84 = spC4;
                if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
                    var_r3_15 = 1;
                }
                if (var_r3_15 != 0) {
                    var_r4_10 = 0;
                    if ((sp80 != NULL) && ((u32) *sp80 == sp84)) {
                        var_r4_10 = 1;
                    }
                    if (var_r4_10 != 0) {
                        var_r3_16 = sp80;
                    } else {
                        var_r3_16 = NULL;
                    }
                    fn_800D59A0(var_r3_16, 0, (s32) spC0, ((s32)0));
                }
            }
            var_r3_17 = 0;
            sp78 = (u32 *) spC0;
            sp7C = spC4;
            if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
                var_r3_17 = 1;
            }
            if (var_r3_17 != 0) {
                var_r4_11 = 0;
                if ((sp78 != NULL) && ((u32) *sp78 == sp7C)) {
                    var_r4_11 = 1;
                }
                if (var_r4_11 != 0) {
                    var_r3_18 = sp78;
                } else {
                    var_r3_18 = NULL;
                }
                fn_800D59A0(var_r3_18, 1, (s32) spC0, ((s32)0));
            }
            var_r3_19 = 0;
            sp70 = (u32 *) spC0;
            sp74 = spC4;
            if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
                var_r3_19 = 1;
            }
            if (var_r3_19 != 0) {
                var_r4_12 = 0;
                if ((sp70 != NULL) && ((u32) *sp70 == sp74)) {
                    var_r4_12 = 1;
                }
                if (var_r4_12 != 0) {
                    var_r3_20 = sp70;
                } else {
                    var_r3_20 = NULL;
                }
                fn_800D5D08(var_r3_20, (void *) var_r23, 1, 0);
            }
            if (temp_r29 != 0) {
                var_r3_21 = 0;
                sp68 = (u32 *) spC0;
                sp6C = spC4;
                if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
                    var_r3_21 = 1;
                }
                if (var_r3_21 != 0) {
                    var_r4_13 = 0;
                    if ((sp68 != NULL) && ((u32) *sp68 == sp6C)) {
                        var_r4_13 = 1;
                    }
                    if (var_r4_13 != 0) {
                        var_r3_22 = sp68;
                    } else {
                        var_r3_22 = NULL;
                    }
                    if ((u16) **M2C_FIELD(var_r3_22, u16 ***, 0x38) == 0x2A5) {
                        var_r4_14 = 0;
                        if ((sp68 != NULL) && ((u32) *sp68 == sp6C)) {
                            var_r4_14 = 1;
                        }
                        if (var_r4_14 != 0) {
                            var_r3_23 = sp68;
                        } else {
                            var_r3_23 = NULL;
                        }
                        if ((s32) M2C_FIELD(var_r3_23, u8 *, 0x1D6) > 0) {
                            var_r4_15 = 0;
                            if ((sp68 != NULL) && ((u32) *sp68 == sp6C)) {
                                var_r4_15 = 1;
                            }
                            if (var_r4_15 != 0) {
                                var_r3_24 = sp68;
                            } else {
                                var_r3_24 = NULL;
                            }
                            fn_800D8FC8(M2C_FIELD(var_r3_24, void **, 0x1D8), (s32) temp_r29, (s32) spC0);
                        }
                    }
                }
            }
            if (var_r27 == 0x36) {
                var_r3_25 = 0;
                sp10 = (u32 *) spC0;
                sp14 = spC4;
                if ((spC0 != 0) && ((u32) *spC0 == spC4)) {
                    var_r3_25 = 1;
                }
                if (var_r3_25 != 0) {
                    var_r4_16 = 0;
                    spD8 = lbl_8038938C;
                    spDC = lbl_8038938C;
                    spE0 = lbl_80389460;
                    spE4 = lbl_8038938C;
                    spE8 = lbl_8038938C;
                    spEC = lbl_8038938C;
                    if ((sp10 != NULL) && ((u32) *sp10 == sp14)) {
                        var_r4_16 = 1;
                    }
                    if (var_r4_16 != 0) {
                        var_r3_26 = sp10;
                    } else {
                        var_r3_26 = NULL;
                    }
                    fn_800D5B94(var_r3_26, &spD8, &spE4);
                }
            }
        }
    }
    if (temp_r25 != 0) {
        temp_f24_2 = var_f31 * var_f30;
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
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r20_2, -1, 0x400);
            temp_r3_12 = temp_ret_3;
            var_r22_5 = temp_r3_12;
            if (var_r22_5 == 0) {
                var_r22_5 = 0;
            } else {
                fn_800D664C(temp_r3_12, lbl_803862B4 + (temp_r21_3 * 4), (u32) (temp_r20_2 + 0x58), (u32) (temp_r20_2 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret_3)));
                if ((u8) M2C_FIELD(var_r22_5, u8 *, 0x1D6) == 0) {
                    if (var_r22_5 != 0) {
                        fn_800D65BC(var_r22_5);
                    }
                    var_r22_5 = 0;
                }
            }
            if (var_r22_5 != 0) {
                if (&spB8 != NULL) {
                    spB8 = (unsigned int *) (var_r22_5);
                    if (var_r22_5 != 0) {
                        var_r0_8 = M2C_FIELD(var_r22_5, u32 *, 0);
                    } else {
                        var_r0_8 = -1U;
                    }
                    spBC = var_r0_8;
                }
                fn_800D56C4(var_r22_5);
                if (arg0 != 0) {
                    var_r0_9 = arg0;
                } else {
                    var_r0_9 = (u32) lbl_80386178;
                }
                M2C_FIELD(var_r22_5, u32 *, 0x1AC) = var_r0_9;
                temp_r3_13 = M2C_FIELD(var_r22_5, u32 *, 0x1AC);
                if (temp_r3_13 != 0) {
                    var_r0_10 = M2C_FIELD(temp_r3_13, M2C_UNK *, 0);
                } else {
                    var_r0_10 = -1;
                }
                M2C_FIELD(var_r22_5, s32 *, 0x1B0) = var_r0_10;
                fn_800D637C((void *) var_r22_5, &spF0);
                fn_800D631C((void *) var_r22_5, (s32) &spC8, 0);
                fn_800D624C((void *) var_r22_5, ((s32)0));
                if ((u32) lbl_8038617C != 0U) {
                    M2C_FIELD(var_r22_5, u8 *, 0x46) = (u8) (M2C_FIELD(var_r22_5, u8 *, 0x46) | 1);
                }
                if ((u32) lbl_80386180 != 0U) {
                    fn_800D5B34((void *) var_r22_5, 0);
                }
                fn_800D59A0((void *) var_r22_5, 1, ((s32)0), ((s32)0));
                M2C_FIELD(var_r22_5, u16 *, 0x44) = (u16) (M2C_FIELD(var_r22_5, u16 *, 0x44) | 0x100);
            }
        }
        var_r4_17 = 0;
        if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
            var_r4_17 = 1;
        }
        if (var_r4_17 != 0) {
            var_r3_27 = 0;
            sp60 = (u32 *) spB8;
            sp64 = spBC;
            if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                var_r3_27 = 1;
            }
            if (var_r3_27 != 0) {
                var_r4_18 = 0;
                if ((sp60 != NULL) && ((u32) *sp60 == sp64)) {
                    var_r4_18 = 1;
                }
                if (var_r4_18 != 0) {
                    var_r3_28 = sp60;
                } else {
                    var_r3_28 = NULL;
                }
                fn_800D6560(var_r3_28, (void *) arg2);
            }
            if (arg3 != 0) {
                var_r3_29 = 0;
                sp58 = (u32 *) spB8;
                sp5C = spBC;
                if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                    var_r3_29 = 1;
                }
                if (var_r3_29 != 0) {
                    var_r4_19 = 0;
                    if ((sp58 != NULL) && ((u32) *sp58 == sp5C)) {
                        var_r4_19 = 1;
                    }
                    if (var_r4_19 != 0) {
                        var_r3_30 = sp58;
                    } else {
                        var_r3_30 = NULL;
                    }
                    fn_800D6470((s32) var_r3_30, (void *) arg3);
                }
            }
            var_r3_31 = 0;
            sp50 = (u32 *) spB8;
            sp54 = spBC;
            if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                var_r3_31 = 1;
            }
            if (var_r3_31 != 0) {
                var_r4_20 = 0;
                if ((sp50 != NULL) && ((u32) *sp50 == sp54)) {
                    var_r4_20 = 1;
                }
                if (var_r4_20 != 0) {
                    var_r3_32 = sp50;
                } else {
                    var_r3_32 = NULL;
                }
                fn_800D5B6C(var_r3_32, (s32) var_r4_20);
            }
            var_r3_33 = 0;
            sp48 = (u32 *) spB8;
            sp4C = spBC;
            if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                var_r3_33 = 1;
            }
            if (var_r3_33 != 0) {
                var_r4_21 = 0;
                if ((sp48 != NULL) && ((u32) *sp48 == sp4C)) {
                    var_r4_21 = 1;
                }
                if (var_r4_21 != 0) {
                    var_r3_34 = sp48;
                } else {
                    var_r3_34 = NULL;
                }
                fn_800D5B5C(var_r3_34, (s32) var_r4_21);
            }
            if (var_f28 > lbl_803893D4) {
                var_r3_35 = 0;
                sp40 = (u32 *) spB8;
                sp44 = spBC;
                if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                    var_r3_35 = 1;
                }
                if (var_r3_35 != 0) {
                    var_r4_22 = 0;
                    if ((sp40 != NULL) && ((u32) *sp40 == sp44)) {
                        var_r4_22 = 1;
                    }
                    if (var_r4_22 != 0) {
                        var_r3_36 = sp40;
                    } else {
                        var_r3_36 = NULL;
                    }
                    fn_800D59A0(var_r3_36, 0, (s32) spB8, ((s32)0));
                }
            }
            var_r3_37 = 0;
            sp38 = (u32 *) spB8;
            sp3C = spBC;
            if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                var_r3_37 = 1;
            }
            if (var_r3_37 != 0) {
                var_r4_23 = 0;
                if ((sp38 != NULL) && ((u32) *sp38 == sp3C)) {
                    var_r4_23 = 1;
                }
                if (var_r4_23 != 0) {
                    var_r3_38 = sp38;
                } else {
                    var_r3_38 = NULL;
                }
                fn_800D59A0(var_r3_38, 1, (s32) spB8, ((s32)0));
            }
            var_r3_39 = 0;
            sp30 = (u32 *) spB8;
            sp34 = spBC;
            if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                var_r3_39 = 1;
            }
            if (var_r3_39 != 0) {
                var_r4_24 = 0;
                if ((sp30 != NULL) && ((u32) *sp30 == sp34)) {
                    var_r4_24 = 1;
                }
                if (var_r4_24 != 0) {
                    var_r3_40 = sp30;
                } else {
                    var_r3_40 = NULL;
                }
                fn_800D5D08(var_r3_40, (void *) var_r23, 1, 0);
            }
            var_r3_41 = 0;
            sp28 = (u32 *) spB8;
            sp2C = spBC;
            if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                var_r3_41 = 1;
            }
            if (var_r3_41 != 0) {
                var_r4_25 = 0;
                if ((sp28 != NULL) && ((u32) *sp28 == sp2C)) {
                    var_r4_25 = 1;
                }
                if (var_r4_25 != 0) {
                    var_r3_42 = sp28;
                } else {
                    var_r3_42 = NULL;
                }
                fn_800D5B34(var_r3_42, 0);
            }
            var_r3_43 = 0;
            sp20 = (u32 *) spB8;
            sp24 = spBC;
            if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                var_r3_43 = 1;
            }
            if (var_r3_43 != 0) {
                var_r4_26 = 0;
                if ((sp20 != NULL) && ((u32) *sp20 == sp24)) {
                    var_r4_26 = 1;
                }
                if (var_r4_26 != 0) {
                    var_r3_44 = sp20;
                } else {
                    var_r3_44 = NULL;
                }
                fn_800D58B8(var_r3_44, 1, -1);
            }
            if ((temp_r25 == 0x246) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 2)) {
                var_r3_45 = 0;
                sp18 = (u32 *) spB8;
                sp1C = spBC;
                if ((spB8 != 0) && ((u32) *spB8 == spBC)) {
                    var_r3_45 = 1;
                }
                if (var_r3_45 != 0) {
                    var_r4_27 = 0;
                    if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
                        var_r4_27 = 1;
                    }
                    if (var_r4_27 != 0) {
                        var_r3_46 = sp18;
                    } else {
                        var_r3_46 = NULL;
                    }
                    fn_800D5B5C(var_r3_46, (s32) var_r4_27);
                }
            }
        }
    }
}
