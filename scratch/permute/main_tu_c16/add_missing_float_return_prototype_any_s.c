#include "types.h"

extern M2C_UNK fn_800A97AC();                              /* extern */
extern M2C_UNK fn_800C29C4();                              /* extern */
extern M2C_UNK fn_80114CD8();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80200B40;
__declspec(section ".data") extern M2C_UNK lbl_8021CF38;
__declspec(section ".data") extern M2C_UNK lbl_80223560;
__declspec(section ".data") extern M2C_UNK lbl_802991A0;
__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern void *lbl_80385B9C;
extern s8 lbl_80386148;
extern const f32 lbl_80386C48;
extern const f32 lbl_80386C4C;

    extern M2C_UNK jumptable_8021D0DC;
    extern M2C_UNK fn_80010F64;
    extern M2C_UNK fn_80010F88;
    extern M2C_UNK fn_800110F0;
void fn_8000ECC8(u32 arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_5;
    M2C_UNK *var_r3_10;
    M2C_UNK *var_r3_12;
    M2C_UNK *var_r3_13;
    M2C_UNK *var_r3_14;
    M2C_UNK *var_r3_15;
    M2C_UNK *var_r3_16;
    M2C_UNK *var_r3_17;
    M2C_UNK *var_r3_18;
    M2C_UNK *var_r3_19;
    M2C_UNK *var_r3_20;
    M2C_UNK *var_r3_21;
    M2C_UNK *var_r3_22;
    M2C_UNK *var_r3_2;
    M2C_UNK *var_r3_3;
    M2C_UNK *var_r3_4;
    M2C_UNK *var_r3_5;
    M2C_UNK *var_r3_6;
    M2C_UNK *var_r3_7;
    M2C_UNK *var_r3_8;
    M2C_UNK *var_r3_9;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_6;
    M2C_UNK *var_r5_2;
    M2C_UNK *var_r7;
    s32 temp_ret;
    s32 var_ctr;
    s32 var_ctr_10;
    s32 var_ctr_11;
    s32 var_ctr_12;
    s32 var_ctr_13;
    s32 var_ctr_14;
    s32 var_ctr_15;
    s32 var_ctr_16;
    s32 var_ctr_17;
    s32 var_ctr_18;
    s32 var_ctr_19;
    s32 var_ctr_20;
    s32 var_ctr_21;
    s32 var_ctr_22;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_ctr_7;
    s32 var_ctr_8;
    s32 var_ctr_9;
    s32 var_r29;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r4_7;
    u32 temp_r0;
    u32 temp_r31;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret_2;
    u32 var_r3;
    u32 var_r3_11;
    u32 var_r4_5;
    u32 var_r5;
    u8 temp_r0_100;
    u8 temp_r0_101;
    u8 temp_r0_102;
    u8 temp_r0_103;
    u8 temp_r0_104;
    u8 temp_r0_105;
    u8 temp_r0_106;
    u8 temp_r0_107;
    u8 temp_r0_108;
    u8 temp_r0_109;
    u8 temp_r0_10;
    u8 temp_r0_110;
    u8 temp_r0_111;
    u8 temp_r0_112;
    u8 temp_r0_113;
    u8 temp_r0_114;
    u8 temp_r0_115;
    u8 temp_r0_116;
    u8 temp_r0_117;
    u8 temp_r0_118;
    u8 temp_r0_119;
    u8 temp_r0_11;
    u8 temp_r0_120;
    u8 temp_r0_121;
    u8 temp_r0_122;
    u8 temp_r0_123;
    u8 temp_r0_124;
    u8 temp_r0_125;
    u8 temp_r0_126;
    u8 temp_r0_127;
    u8 temp_r0_128;
    u8 temp_r0_129;
    u8 temp_r0_12;
    u8 temp_r0_130;
    u8 temp_r0_131;
    u8 temp_r0_132;
    u8 temp_r0_133;
    u8 temp_r0_134;
    u8 temp_r0_13;
    u8 temp_r0_14;
    u8 temp_r0_15;
    u8 temp_r0_16;
    u8 temp_r0_17;
    u8 temp_r0_18;
    u8 temp_r0_19;
    u8 temp_r0_20;
    u8 temp_r0_21;
    u8 temp_r0_22;
    u8 temp_r0_23;
    u8 temp_r0_24;
    u8 temp_r0_25;
    u8 temp_r0_26;
    u8 temp_r0_27;
    u8 temp_r0_28;
    u8 temp_r0_29;
    u8 temp_r0_2;
    u8 temp_r0_30;
    u8 temp_r0_31;
    u8 temp_r0_32;
    u8 temp_r0_33;
    u8 temp_r0_34;
    u8 temp_r0_35;
    u8 temp_r0_36;
    u8 temp_r0_37;
    u8 temp_r0_38;
    u8 temp_r0_39;
    u8 temp_r0_3;
    u8 temp_r0_40;
    u8 temp_r0_41;
    u8 temp_r0_42;
    u8 temp_r0_43;
    u8 temp_r0_44;
    u8 temp_r0_45;
    u8 temp_r0_46;
    u8 temp_r0_47;
    u8 temp_r0_48;
    u8 temp_r0_49;
    u8 temp_r0_4;
    u8 temp_r0_50;
    u8 temp_r0_51;
    u8 temp_r0_52;
    u8 temp_r0_53;
    u8 temp_r0_54;
    u8 temp_r0_55;
    u8 temp_r0_56;
    u8 temp_r0_57;
    u8 temp_r0_58;
    u8 temp_r0_59;
    u8 temp_r0_5;
    u8 temp_r0_60;
    u8 temp_r0_61;
    u8 temp_r0_62;
    u8 temp_r0_63;
    u8 temp_r0_64;
    u8 temp_r0_65;
    u8 temp_r0_66;
    u8 temp_r0_67;
    u8 temp_r0_68;
    u8 temp_r0_69;
    u8 temp_r0_6;
    u8 temp_r0_70;
    u8 temp_r0_71;
    u8 temp_r0_72;
    u8 temp_r0_73;
    u8 temp_r0_74;
    u8 temp_r0_75;
    u8 temp_r0_76;
    u8 temp_r0_77;
    u8 temp_r0_78;
    u8 temp_r0_79;
    u8 temp_r0_7;
    u8 temp_r0_80;
    u8 temp_r0_81;
    u8 temp_r0_82;
    u8 temp_r0_83;
    u8 temp_r0_84;
    u8 temp_r0_85;
    u8 temp_r0_86;
    u8 temp_r0_87;
    u8 temp_r0_88;
    u8 temp_r0_89;
    u8 temp_r0_8;
    u8 temp_r0_90;
    u8 temp_r0_91;
    u8 temp_r0_92;
    u8 temp_r0_93;
    u8 temp_r0_94;
    u8 temp_r0_95;
    u8 temp_r0_96;
    u8 temp_r0_97;
    u8 temp_r0_98;
    u8 temp_r0_99;
    u8 temp_r0_9;
    u8 temp_r29_12;
    u8 temp_r29_13;
    u8 temp_r29_5;
    u8 temp_r29_9;
    u8 temp_r4_6;
    u8 var_r0;
    u8 var_r3_23;
    u8 var_r4_4;
    void *temp_r29;
    void *temp_r29_10;
    void *temp_r29_11;
    void *temp_r29_14;
    void *temp_r29_15;
    void *temp_r29_2;
    void *temp_r29_3;
    void *temp_r29_4;
    void *temp_r29_6;
    void *temp_r29_7;
    void *temp_r29_8;

    var_r3 = arg0;
    temp_r31 = var_r3;
    temp_r0 = M2C_FIELD(var_r3, u32 *, 0x34);
    if (temp_r0 <= 0x24U) {
        var_r4 = &jumptable_8021D0DC;
        switch (temp_r0) {                          /* switch 1 */
        case 35:                                    /* switch 1 */
            fn_800956EC();
            lbl_80386148 = 0;
            temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r31, -1, 0x98);
            if (temp_r3 != 0) {
                M2C_FIELD(temp_r3, u32 *, 0x20) = (u32) fn_800110F0;
                M2C_FIELD(temp_r3, u32 *, 0x2C) = (u32) fn_80010F88;
                M2C_FIELD(temp_r3, u32 *, 0x28) = (u32) fn_80010F64;
                M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
                M2C_FIELD(&lbl_802991A0, f32 *, 8) = (f32) lbl_80386C48;
                M2C_FIELD(&lbl_802991A0, f32 *, 4) = (f32) lbl_80386C48;
                M2C_FIELD(&lbl_802991A0, f32 *, 0) = (f32) lbl_80386C48;
            }
            M2C_FIELD(temp_r31, u32 *, 0x34) = 0x24U;
            return;
        case 36:                                    /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                M2C_FIELD(&lbl_802991A0, f32 *, 8) = (f32) lbl_80386C48;
                M2C_FIELD(&lbl_802991A0, f32 *, 4) = (f32) lbl_80386C48;
                M2C_FIELD(&lbl_802991A0, f32 *, 0) = (f32) lbl_80386C48;
                M2C_FIELD(temp_r31, u32 *, 0x34) = 3U;
                return;
            }
            break;
        case 0:                                     /* switch 1 */
            fn_8001D398(0);
            fn_8001D398(0xB);
            M2C_FIELD(&lbl_802991A0, f32 *, 8) = (f32) lbl_80386C48;
            M2C_FIELD(&lbl_802991A0, f32 *, 4) = (f32) lbl_80386C48;
            M2C_FIELD(&lbl_802991A0, f32 *, 0) = (f32) lbl_80386C48;
            M2C_FIELD(temp_r31, s32 *, 0x40) = 0x1E;
            M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
            return;
        case 4:                                     /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                M2C_FIELD(&lbl_802A2B60, s16 *, 0x148) = 0;
                M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = 0;
                M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C) = 0U;
                temp_r29 = M2C_FIELD(temp_r31, void **, 0x10);
                if ((M2C_UNK *) M2C_FIELD(temp_r29, M2C_UNK **, 0x88) == NULL) {
                    M2C_FIELD(temp_r29, M2C_UNK **, 0x88) = (int *) (fn_8001A938((s32) temp_r29, &lbl_80200B40, 0, NULL));
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 5U;
                return;
            }
            break;
        case 5:                                     /* switch 1 */
            if ((s8) M2C_FIELD(M2C_FIELD(lbl_80385B9C, void **, 0x88), u8 *, 0x54) == 0) {
                spC = 1;
                sp10 = M2C_FIELD(temp_r31, s32 *, 0x40);
                var_r4 = (M2C_UNK *) (u32) (u64) fn_8001A938((s32) var_r3, (u8 *)&lbl_80200B40 + 0xC, 2, &spC);
                M2C_FIELD(temp_r31, u32 *, 0x34) = 6U;
            case 6:                                 /* switch 1 */
                if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                    switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1B)) { /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 2U;
                        return;
                    case 3:                         /* switch 2 */
                        temp_r29_2 = M2C_FIELD(temp_r31, void **, 0x10);
                        temp_r4 = M2C_FIELD(temp_r29_2, M2C_UNK **, 0x88);
                        if (temp_r4 != NULL) {
                            fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4);
                            fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(temp_r29_2, M2C_UNK **, 0x88));
                            M2C_FIELD(temp_r29_2, M2C_UNK **, 0x88) = NULL;
                        }
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 3U;
                        return;
                    default:                        /* switch 2 */
                        M2C_FIELD(temp_r31, s8 *, 0x58) = 0;
                        temp_ret = fn_8001D83C((s32) &lbl_802995E0, (s32) var_r4, ((s32)0));
                        fn_8001D5B4(M2C_FIELD(&lbl_802995E0, u32 *, 0x24), (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0), (*( f32 *)(void *)&(temp_ret)));
                        var_r3_2 = &lbl_8021CF38;
                        M2C_FIELD(&lbl_802A2B60, s16 *, 0x148) = 0;
                        var_ctr = 4;
loop_24:
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_2, u8 *, 0)) {

                        } else {
                            temp_r0_2 = M2C_FIELD(var_r3_2, u8 *, 0xB);
                            var_r3_2 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_2) {

                            } else {
                                temp_r0_3 = M2C_FIELD(var_r3_2, u8 *, 0xB);
                                var_r3_2 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_3) {

                                } else {
                                    temp_r0_4 = M2C_FIELD(var_r3_2, u8 *, 0xB);
                                    var_r3_2 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_4) {

                                    } else {
                                        temp_r0_5 = M2C_FIELD(var_r3_2, u8 *, 0xB);
                                        var_r3_2 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_5) {

                                        } else {
                                            temp_r0_6 = M2C_FIELD(var_r3_2, u8 *, 0xB);
                                            var_r3_2 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_6) {

                                            } else {
                                                temp_r0_7 = M2C_FIELD(var_r3_2, u8 *, 0xB);
                                                var_r3_2 += 0xB;
                                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_7) {

                                                } else {
                                                    var_r3_2 += 0xB;
                                                    var_ctr -= 1;
                                                    if (var_ctr == 0) {
                                                        var_r3_2 = &lbl_8021CF38;
                                                    } else {
                                                        goto loop_24;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        M2C_FIELD(temp_r31, u8 *, 0x5A) = (u8) M2C_FIELD(var_r3_2, u8 *, 1);
                        fn_800A97AC();
                        if ((s32) M2C_FIELD(&lbl_802995E0, u8 *, 0x1B) == 2) {
                            temp_r29_3 = M2C_FIELD(temp_r31, void **, 0x10);
                            temp_r4_2 = M2C_FIELD(temp_r29_3, M2C_UNK **, 0x88);
                            if (temp_r4_2 != NULL) {
                                fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4_2);
                                fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(temp_r29_3, M2C_UNK **, 0x88));
                                M2C_FIELD(temp_r29_3, M2C_UNK **, 0x88) = NULL;
                            }
                            M2C_FIELD(temp_r31, u32 *, 0x34) = 0xCU;
                            return;
                        }
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1F) {
                            M2C_FIELD(temp_r31, u32 *, 0x34) = 0x19U;
                            return;
                        }
                        if ((s32) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) == 1) {
                            temp_r29_4 = M2C_FIELD(temp_r31, void **, 0x10);
                            temp_r4_3 = M2C_FIELD(temp_r29_4, M2C_UNK **, 0x88);
                            if (temp_r4_3 != NULL) {
                                fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4_3);
                                fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(temp_r29_4, M2C_UNK **, 0x88));
                                M2C_FIELD(temp_r29_4, M2C_UNK **, 0x88) = NULL;
                            }
                            M2C_FIELD(temp_r31, u32 *, 0x34) = 0xAU;
                            return;
                        }
                        var_r3_3 = &lbl_8021CF38;
                        var_r4_2 = 0;
                        var_ctr_2 = 4;
loop_51:
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_3, u8 *, 0)) {

                        } else {
                            temp_r0_8 = M2C_FIELD(var_r3_3, u8 *, 0xB);
                            var_r3_3 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_8) {

                            } else {
                                temp_r0_9 = M2C_FIELD(var_r3_3, u8 *, 0xB);
                                var_r3_3 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_9) {

                                } else {
                                    temp_r0_10 = M2C_FIELD(var_r3_3, u8 *, 0xB);
                                    var_r3_3 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_10) {

                                    } else {
                                        temp_r0_11 = M2C_FIELD(var_r3_3, u8 *, 0xB);
                                        var_r3_3 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_11) {

                                        } else {
                                            temp_r0_12 = M2C_FIELD(var_r3_3, u8 *, 0xB);
                                            var_r3_3 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_12) {

                                            } else {
                                                temp_r0_13 = M2C_FIELD(var_r3_3, u8 *, 0xB);
                                                var_r3_3 += 0xB;
                                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_13) {

                                                } else {
                                                    var_r4_2 += 6;
                                                    var_r3_3 += 0xB;
                                                    var_ctr_2 -= 1;
                                                    if (var_ctr_2 == 0) {
                                                        var_r3_3 = &lbl_8021CF38;
                                                    } else {
                                                        goto loop_51;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        temp_r29_5 = M2C_FIELD(var_r3_3, u8 *, 7);
                        if ((s8) temp_r29_5 != 0) {
                            fn_80016FA8((s32) var_r3_3, var_r4_2, (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C));
                            fn_800C2E18((s32) temp_r31, (s32) (s8) temp_r29_5);
                        }
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 7U;
                        return;
                    }
                }
            }
            break;
        case 3:                                     /* switch 1 */
            fn_80016FA8((s32) var_r3, (s32) &jumptable_8021D0DC, ((s32)0));
            fn_800C2E18((s32) temp_r31, 0);
            M2C_FIELD(temp_r31, s32 *, 0x40) = 0x1E;
            M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
            return;
        case 7:                                     /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                var_r3_4 = &lbl_8021CF38;
                var_ctr_3 = 4;
loop_73:
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_4, u8 *, 0)) {

                } else {
                    temp_r0_14 = M2C_FIELD(var_r3_4, u8 *, 0xB);
                    var_r3_4 += 0xB;
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_14) {

                    } else {
                        temp_r0_15 = M2C_FIELD(var_r3_4, u8 *, 0xB);
                        var_r3_4 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_15) {

                        } else {
                            temp_r0_16 = M2C_FIELD(var_r3_4, u8 *, 0xB);
                            var_r3_4 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_16) {

                            } else {
                                temp_r0_17 = M2C_FIELD(var_r3_4, u8 *, 0xB);
                                var_r3_4 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_17) {

                                } else {
                                    temp_r0_18 = M2C_FIELD(var_r3_4, u8 *, 0xB);
                                    var_r3_4 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_18) {

                                    } else {
                                        temp_r0_19 = M2C_FIELD(var_r3_4, u8 *, 0xB);
                                        var_r3_4 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_19) {

                                        } else {
                                            var_r3_4 += 0xB;
                                            var_ctr_3 -= 1;
                                            if (var_ctr_3 == 0) {
                                                var_r3_4 = &lbl_8021CF38;
                                            } else {
                                                goto loop_73;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if ((s8) M2C_FIELD(var_r3_4, u8 *, 0xA) == 0) {
                    temp_r29_6 = M2C_FIELD(temp_r31, void **, 0x10);
                    temp_r4_4 = M2C_FIELD(temp_r29_6, M2C_UNK **, 0x88);
                    if (temp_r4_4 != NULL) {
                        fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4_4);
                        fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(temp_r29_6, M2C_UNK **, 0x88));
                        M2C_FIELD(temp_r29_6, M2C_UNK **, 0x88) = NULL;
                    }
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 0xAU;
                    return;
                }
                temp_r29_7 = M2C_FIELD(temp_r31, void **, 0x10);
                if ((M2C_UNK *) M2C_FIELD(temp_r29_7, M2C_UNK **, 0x88) == NULL) {
                    M2C_FIELD(temp_r29_7, M2C_UNK **, 0x88) = (int *) (fn_8001A938((s32) temp_r29_7, &lbl_80200B40, 0, NULL));
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 8U;
            case 8:                                 /* switch 1 */
                if ((s8) M2C_FIELD(M2C_FIELD(lbl_80385B9C, void **, 0x88), u8 *, 0x54) == 0) {
                    var_r29 = 1;
                    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 0) {
                        var_r29 = M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1;
                    }
                    spC = var_r29 + (fn_8001EDAC((u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C)) * 2);
                    fn_8001A938((s32) temp_r31, (u8 *)&lbl_80200B40 + 0x18, 1, &spC);
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 9U;
                    return;
                }
            }
            break;
        case 9:                                     /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                lbl_80386148 = 1;
                temp_r29_8 = M2C_FIELD(temp_r31, void **, 0x10);
                temp_r4_5 = M2C_FIELD(temp_r29_8, M2C_UNK **, 0x88);
                if (temp_r4_5 != NULL) {
                    fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4_5);
                    fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(temp_r29_8, M2C_UNK **, 0x88));
                    M2C_FIELD(temp_r29_8, M2C_UNK **, 0x88) = NULL;
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0xAU;
                return;
            }
            break;
        case 10:                                    /* switch 1 */
            if ((s32) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) != 1) {
                var_r3_5 = &lbl_8021CF38;
                var_r4_3 = 0;
                var_ctr_4 = 4;
loop_106:
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_5, u8 *, 0)) {

                } else {
                    temp_r0_20 = M2C_FIELD(var_r3_5, u8 *, 0xB);
                    var_r3_5 += 0xB;
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_20) {

                    } else {
                        temp_r0_21 = M2C_FIELD(var_r3_5, u8 *, 0xB);
                        var_r3_5 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_21) {

                        } else {
                            temp_r0_22 = M2C_FIELD(var_r3_5, u8 *, 0xB);
                            var_r3_5 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_22) {

                            } else {
                                temp_r0_23 = M2C_FIELD(var_r3_5, u8 *, 0xB);
                                var_r3_5 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_23) {

                                } else {
                                    temp_r0_24 = M2C_FIELD(var_r3_5, u8 *, 0xB);
                                    var_r3_5 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_24) {

                                    } else {
                                        temp_r0_25 = M2C_FIELD(var_r3_5, u8 *, 0xB);
                                        var_r3_5 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_25) {

                                        } else {
                                            var_r4_3 += 6;
                                            var_r3_5 += 0xB;
                                            var_ctr_4 -= 1;
                                            if (var_ctr_4 == 0) {
                                                var_r3_5 = &lbl_8021CF38;
                                            } else {
                                                goto loop_106;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                temp_r29_9 = M2C_FIELD(var_r3_5, u8 *, 8);
                if ((s8) temp_r29_9 != 0) {
                    fn_80016FA8((s32) var_r3_5, var_r4_3, (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C));
                    fn_800C2E18((s32) temp_r31, (s32) (s8) temp_r29_9);
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 0xBU;
                    return;
                }
                goto block_124;
            }
block_124:
            M2C_FIELD(temp_r31, u32 *, 0x34) = 0xCU;
            return;
        case 11:                                    /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0xCU;
                return;
            }
            break;
        case 12:                                    /* switch 1 */
            fn_8001D5B4((u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C), (u32) &jumptable_8021D0DC, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(&lbl_802A2B60, s16 *, 0x148) = 0;
            switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1B)) { /* switch 3; irregular */
            case 1:                                 /* switch 3 */
                fn_8001D594();
                lbl_80386148 = 1;
                M2C_FIELD(temp_r31, u32 *, 0x80) = fn_8005F470(temp_r31, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C), 1U, 1U);
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0xDU;
                return;
            case 2:                                 /* switch 3 */
                lbl_80386148 = 0;
                M2C_FIELD(temp_r31, u32 *, 0x80) = fn_8005F1D8(temp_r31);
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0xDU;
                return;
            default:                                /* switch 3 */
                M2C_FIELD(temp_r31, u32 *, 0x34) = 2U;
                return;
            }
            break;
        case 13:                                    /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                M2C_FIELD(temp_r31, u32 *, 0x80) = 0U;
                M2C_FIELD(temp_r31, u8 *, 0x5B) = 1U;
                fn_8001D398(0);
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0xEU;
                return;
            }
            temp_r3_2 = M2C_FIELD(temp_r31, u32 *, 0x80);
            if ((temp_r3_2 != 0) && (M2C_FIELD(temp_r3_2, f32 *, 0x44) > lbl_80386C4C)) {
                fn_800A0E08(0x5A);
                return;
            }
            break;
        case 14:                                    /* switch 1 */
            switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1B)) { /* switch 4; irregular */
            case 1:                                 /* switch 4 */
                fn_8001D4F8();
                fn_800B44B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(&lbl_802995E0, u8 *, 0x1E) = 0U;
                switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F)) { /* switch 5; irregular */
                case 0:                             /* switch 5 */
                    if ((s8) M2C_FIELD(temp_r31, u8 *, 0x5B) != 0) {
                        fn_8001A938((s32) temp_r31, (u8 *)&lbl_80200B40 + 0x24, 0, NULL);
                    } else {
                        fn_8001D398(1);
                    }
                    break;
                case 1:                             /* switch 5 */
                    fn_8001A938((s32) temp_r31, (u8 *)&lbl_80200B40 + 0x30, 0, NULL);
                    break;
                case 2:                             /* switch 5 */
                    fn_8001A938((s32) temp_r31, (u8 *)&lbl_80200B40 + 0x3C, 0, NULL);
                    break;
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0xFU;
                return;
            case 2:                                 /* switch 4 */
                fn_8001D398(0);
                fn_8001A938((s32) temp_r31, (u8 *)&lbl_80200B40 + 0x48, 0, NULL);
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x16U;
                return;
            }
            break;
        case 15:                                    /* switch 1 */
            if (fn_8001AF34() == 0) {
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x10U;
            case 16:                                /* switch 1 */
                switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142)) { /* switch 6; irregular */
                case 1:                             /* switch 6 */
                    if (fn_800A9C74() == 0) {
                        var_r3_6 = &lbl_8021CF38;
                        var_ctr_5 = 4;
loop_166:
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_6, u8 *, 0)) {

                        } else {
                            temp_r0_26 = M2C_FIELD(var_r3_6, u8 *, 0xB);
                            var_r3_6 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_26) {

                            } else {
                                temp_r0_27 = M2C_FIELD(var_r3_6, u8 *, 0xB);
                                var_r3_6 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_27) {

                                } else {
                                    temp_r0_28 = M2C_FIELD(var_r3_6, u8 *, 0xB);
                                    var_r3_6 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_28) {

                                    } else {
                                        temp_r0_29 = M2C_FIELD(var_r3_6, u8 *, 0xB);
                                        var_r3_6 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_29) {

                                        } else {
                                            temp_r0_30 = M2C_FIELD(var_r3_6, u8 *, 0xB);
                                            var_r3_6 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_30) {

                                            } else {
                                                temp_r0_31 = M2C_FIELD(var_r3_6, u8 *, 0xB);
                                                var_r3_6 += 0xB;
                                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_31) {

                                                } else {
                                                    var_r3_6 += 0xB;
                                                    var_ctr_5 -= 1;
                                                    if (var_ctr_5 == 0) {
                                                        var_r3_6 = &lbl_8021CF38;
                                                    } else {
                                                        goto loop_166;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if ((s8) M2C_FIELD(var_r3_6, u8 *, 4) == 0) {
                            fn_8001D398(3);
                            return;
                        }
                        if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x1A8) == 0) {
                            M2C_FIELD(temp_r31, s32 *, 0x94) = 0;
                            var_r3_7 = &lbl_8021CF38;
                            var_ctr_6 = 4;
loop_186:
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_7, u8 *, 0)) {

                            } else {
                                temp_r0_32 = M2C_FIELD(var_r3_7, u8 *, 0xB);
                                var_r3_7 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_32) {

                                } else {
                                    temp_r0_33 = M2C_FIELD(var_r3_7, u8 *, 0xB);
                                    var_r3_7 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_33) {

                                    } else {
                                        temp_r0_34 = M2C_FIELD(var_r3_7, u8 *, 0xB);
                                        var_r3_7 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_34) {

                                        } else {
                                            temp_r0_35 = M2C_FIELD(var_r3_7, u8 *, 0xB);
                                            var_r3_7 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_35) {

                                            } else {
                                                temp_r0_36 = M2C_FIELD(var_r3_7, u8 *, 0xB);
                                                var_r3_7 += 0xB;
                                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_36) {

                                                } else {
                                                    temp_r0_37 = M2C_FIELD(var_r3_7, u8 *, 0xB);
                                                    var_r3_7 += 0xB;
                                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_37) {

                                                    } else {
                                                        var_r3_7 += 0xB;
                                                        var_ctr_6 -= 1;
                                                        if (var_ctr_6 == 0) {
                                                            var_r3_7 = &lbl_8021CF38;
                                                        } else {
                                                            goto loop_186;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            fn_800A9C40((s32) (s8) M2C_FIELD(var_r3_7, u8 *, 4));
                            return;
                        }
                    }
                    break;
                case 2:                             /* switch 6 */
                    fn_800AA0B8(&sp8);
                    if (sp8 != 0xB) {
                        return;
                    }
                    if ((s32) M2C_FIELD(temp_r31, s32 *, 0x94) == 0) {
                        M2C_FIELD(temp_r31, s32 *, 0x94) = 1;
                        fn_8001A938(M2C_FIELD(&lbl_802A2B60, s32 *, 0x180), (u8 *)&lbl_80200B40 + 0x54, 0, NULL);
                        return;
                    }
                    break;
                case 7:                             /* switch 6 */
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C) != 0) {
                        fn_8001B2C4();
                        switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D)) { /* switch 7; irregular */
                        default:                    /* switch 7 */
                            M2C_FIELD(temp_r31, s32 *, 0x40) = 0xB;
                            break;
                        case 1:                     /* switch 7 */
                            M2C_FIELD(temp_r31, s32 *, 0x40) = 0xD;
                            break;
                        case 2:                     /* switch 7 */
                            M2C_FIELD(temp_r31, s32 *, 0x40) = 0xB;
                            break;
                        }
                        fn_8003CE84((u32) &lbl_802B2900, temp_r31);
                        fn_80107464();
                        fn_80109004();
                        fn_8010E7D8();
                        fn_801050A4();
                        fn_80114CD8();
                        fn_801274A4();
                        fn_8005760C();
                        fn_80044770();
                        fn_800714F8();
                        fn_800956EC();
                        fn_80127190();
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
                        return;
                    }
                    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) {
                        var_r7 = &lbl_8021CF38;
                        M2C_FIELD(&lbl_802995E0, u8 *, 0x1E) = 1U;
                        var_ctr_7 = 4;
loop_219:
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r7, u8 *, 0)) {

                        } else {
                            temp_r0_38 = M2C_FIELD(var_r7, u8 *, 0xB);
                            var_r7 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_38) {

                            } else {
                                temp_r0_39 = M2C_FIELD(var_r7, u8 *, 0xB);
                                var_r7 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_39) {

                                } else {
                                    temp_r0_40 = M2C_FIELD(var_r7, u8 *, 0xB);
                                    var_r7 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_40) {

                                    } else {
                                        temp_r0_41 = M2C_FIELD(var_r7, u8 *, 0xB);
                                        var_r7 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_41) {

                                        } else {
                                            temp_r0_42 = M2C_FIELD(var_r7, u8 *, 0xB);
                                            var_r7 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_42) {

                                            } else {
                                                temp_r0_43 = M2C_FIELD(var_r7, u8 *, 0xB);
                                                var_r7 += 0xB;
                                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_43) {

                                                } else {
                                                    var_r7 += 0xB;
                                                    var_ctr_7 -= 1;
                                                    if (var_ctr_7 == 0) {
                                                        var_r7 = &lbl_8021CF38;
                                                    } else {
                                                        goto loop_219;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if ((s8) M2C_FIELD(var_r7, u8 *, 6) != 0) {
                            var_r3_8 = &lbl_8021CF38;
                            var_ctr_8 = 4;
loop_237:
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_8, u8 *, 0)) {

                            } else {
                                temp_r0_44 = M2C_FIELD(var_r3_8, u8 *, 0xB);
                                var_r3_8 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_44) {

                                } else {
                                    temp_r0_45 = M2C_FIELD(var_r3_8, u8 *, 0xB);
                                    var_r3_8 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_45) {

                                    } else {
                                        temp_r0_46 = M2C_FIELD(var_r3_8, u8 *, 0xB);
                                        var_r3_8 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_46) {

                                        } else {
                                            temp_r0_47 = M2C_FIELD(var_r3_8, u8 *, 0xB);
                                            var_r3_8 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_47) {

                                            } else {
                                                temp_r0_48 = M2C_FIELD(var_r3_8, u8 *, 0xB);
                                                var_r3_8 += 0xB;
                                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_48) {

                                                } else {
                                                    temp_r0_49 = M2C_FIELD(var_r3_8, u8 *, 0xB);
                                                    var_r3_8 += 0xB;
                                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_49) {

                                                    } else {
                                                        var_r3_8 += 0xB;
                                                        var_ctr_8 -= 1;
                                                        if (var_ctr_8 == 0) {
                                                            var_r3_8 = &lbl_8021CF38;
                                                        } else {
                                                            goto loop_237;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            fn_800A9C40((s32) (s8) M2C_FIELD(var_r3_8, u8 *, 6));
                            M2C_FIELD(temp_r31, u32 *, 0x34) = 0x13U;
                            return;
                        }
                        switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D)) { /* switch 8; irregular */
                        default:                    /* switch 8 */
                            fn_8001B2C4();
                            M2C_FIELD(temp_r31, s32 *, 0x40) = 0x1E;
                            M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
                            break;
                        case 1:                     /* switch 8 */
                            fn_8001B2C4();
                            M2C_FIELD(temp_r31, s32 *, 0x40) = 0xD;
                            M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
                            break;
                        case 2:                     /* switch 8 */
                            M2C_FIELD(temp_r31, u32 *, 0x34) = 0x17U;
                            break;
                        }
                        fn_8003CE84((u32) &lbl_802B2900, temp_r31);
                        fn_80107464();
                        fn_80109004();
                        fn_8010E7D8();
                        fn_801050A4();
                        fn_80114CD8();
                        fn_801274A4();
                        fn_8005760C();
                        fn_80044770();
                        fn_800714F8();
                        fn_800956EC();
                        fn_80127190();
                        return;
                    }
                    fn_800C29C4();
                    var_r3_9 = &lbl_8021CF38;
                    var_ctr_9 = 4;
loop_264:
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_9, u8 *, 0)) {

                    } else {
                        temp_r0_50 = M2C_FIELD(var_r3_9, u8 *, 0xB);
                        var_r3_9 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_50) {

                        } else {
                            temp_r0_51 = M2C_FIELD(var_r3_9, u8 *, 0xB);
                            var_r3_9 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_51) {

                            } else {
                                temp_r0_52 = M2C_FIELD(var_r3_9, u8 *, 0xB);
                                var_r3_9 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_52) {

                                } else {
                                    temp_r0_53 = M2C_FIELD(var_r3_9, u8 *, 0xB);
                                    var_r3_9 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_53) {

                                    } else {
                                        temp_r0_54 = M2C_FIELD(var_r3_9, u8 *, 0xB);
                                        var_r3_9 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_54) {

                                        } else {
                                            temp_r0_55 = M2C_FIELD(var_r3_9, u8 *, 0xB);
                                            var_r3_9 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_55) {

                                            } else {
                                                var_r3_9 += 0xB;
                                                var_ctr_9 -= 1;
                                                if (var_ctr_9 == 0) {
                                                    var_r3_9 = &lbl_8021CF38;
                                                } else {
                                                    goto loop_264;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    temp_r0_56 = M2C_FIELD(var_r3_9, u8 *, 2);
                    var_r0 = (s8) temp_r0_56 == 0;
                    if ((u8) ((s8) temp_r0_56 == 0) != 0) {
                        var_r3_10 = &lbl_8021CF38;
                        var_ctr_10 = 4;
loop_282:
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_10, u8 *, 0)) {

                        } else {
                            temp_r0_57 = M2C_FIELD(var_r3_10, u8 *, 0xB);
                            var_r3_10 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_57) {

                            } else {
                                temp_r0_58 = M2C_FIELD(var_r3_10, u8 *, 0xB);
                                var_r3_10 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_58) {

                                } else {
                                    temp_r0_59 = M2C_FIELD(var_r3_10, u8 *, 0xB);
                                    var_r3_10 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_59) {

                                    } else {
                                        temp_r0_60 = M2C_FIELD(var_r3_10, u8 *, 0xB);
                                        var_r3_10 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_60) {

                                        } else {
                                            temp_r0_61 = M2C_FIELD(var_r3_10, u8 *, 0xB);
                                            var_r3_10 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_61) {

                                            } else {
                                                temp_r0_62 = M2C_FIELD(var_r3_10, u8 *, 0xB);
                                                var_r3_10 += 0xB;
                                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_62) {

                                                } else {
                                                    var_r3_10 += 0xB;
                                                    var_ctr_10 -= 1;
                                                    if (var_ctr_10 == 0) {
                                                        var_r3_10 = &lbl_8021CF38;
                                                    } else {
                                                        goto loop_282;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        var_r0 = (s8) M2C_FIELD(var_r3_10, u8 *, 3) != 0;
                    }
                    var_r3_11 = 0x12;
                    if (var_r0 != 0) {
                        var_r3_11 = 0x11;
                    }
                    M2C_FIELD(temp_r31, u32 *, 0x34) = var_r3_11;
                    return;
                default:                            /* switch 6 */
                    if (((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) && (fn_8001AFCC() == 0)) {
                        M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C) = 1U;
                        fn_8001D398(7);
                        return;
                    }
                    break;
                }
            }
            break;
        case 17:                                    /* switch 1 */
            if (fn_8001AF34() == 0) {
                lbl_80386148 = 1;
                M2C_FIELD(temp_r31, u32 *, 0x80) = fn_8005F470(temp_r31, (u32) (s8) M2C_FIELD(temp_r31, u8 *, 0x5A), 0U, 1U);
                M2C_FIELD(temp_r31, u32 *, 0x78) = (u32) M2C_FIELD(M2C_FIELD(temp_r31, u32 *, 0x80), u32 *, 0);
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x12U;
            case 18:                                /* switch 1 */
                temp_r3_3 = M2C_FIELD(temp_r31, u32 *, 0x80);
                if ((temp_r3_3 == 0) || ((u32) M2C_FIELD(temp_r3_3, u32 *, 0) != (u32) M2C_FIELD(temp_r31, u32 *, 0x78))) {
                    M2C_FIELD(temp_r31, u32 *, 0x80) = 0U;
                    M2C_FIELD(&lbl_802A2B60, s8 *, 0x1A9) = 1;
                    var_r3_12 = &lbl_8021CF38;
                    var_ctr_11 = 4;
loop_310:
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_12, u8 *, 0)) {

                    } else {
                        temp_r0_63 = M2C_FIELD(var_r3_12, u8 *, 0xB);
                        var_r3_12 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_63) {

                        } else {
                            temp_r0_64 = M2C_FIELD(var_r3_12, u8 *, 0xB);
                            var_r3_12 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_64) {

                            } else {
                                temp_r0_65 = M2C_FIELD(var_r3_12, u8 *, 0xB);
                                var_r3_12 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_65) {

                                } else {
                                    temp_r0_66 = M2C_FIELD(var_r3_12, u8 *, 0xB);
                                    var_r3_12 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_66) {

                                    } else {
                                        temp_r0_67 = M2C_FIELD(var_r3_12, u8 *, 0xB);
                                        var_r3_12 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_67) {

                                        } else {
                                            temp_r0_68 = M2C_FIELD(var_r3_12, u8 *, 0xB);
                                            var_r3_12 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_68) {

                                            } else {
                                                var_r3_12 += 0xB;
                                                var_ctr_11 -= 1;
                                                if (var_ctr_11 == 0) {
                                                    var_r3_12 = &lbl_8021CF38;
                                                } else {
                                                    goto loop_310;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((s8) M2C_FIELD(var_r3_12, u8 *, 5) != 0) {
                        M2C_FIELD(temp_r31, s32 *, 0x94) = 0;
                        var_r3_13 = &lbl_8021CF38;
                        var_ctr_12 = 4;
loop_328:
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_13, u8 *, 0)) {

                        } else {
                            temp_r0_69 = M2C_FIELD(var_r3_13, u8 *, 0xB);
                            var_r3_13 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_69) {

                            } else {
                                temp_r0_70 = M2C_FIELD(var_r3_13, u8 *, 0xB);
                                var_r3_13 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_70) {

                                } else {
                                    temp_r0_71 = M2C_FIELD(var_r3_13, u8 *, 0xB);
                                    var_r3_13 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_71) {

                                    } else {
                                        temp_r0_72 = M2C_FIELD(var_r3_13, u8 *, 0xB);
                                        var_r3_13 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_72) {

                                        } else {
                                            temp_r0_73 = M2C_FIELD(var_r3_13, u8 *, 0xB);
                                            var_r3_13 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_73) {

                                            } else {
                                                temp_r0_74 = M2C_FIELD(var_r3_13, u8 *, 0xB);
                                                var_r3_13 += 0xB;
                                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_74) {

                                                } else {
                                                    var_r3_13 += 0xB;
                                                    var_ctr_12 -= 1;
                                                    if (var_ctr_12 == 0) {
                                                        var_r3_13 = &lbl_8021CF38;
                                                    } else {
                                                        goto loop_328;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        fn_800A9C40((s32) (s8) M2C_FIELD(var_r3_13, u8 *, 5));
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 0x13U;
                        return;
                    }
                    var_r3_14 = &lbl_8021CF38;
                    var_ctr_13 = 4;
loop_346:
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_14, u8 *, 0)) {

                    } else {
                        temp_r0_75 = M2C_FIELD(var_r3_14, u8 *, 0xB);
                        var_r3_14 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_75) {

                        } else {
                            temp_r0_76 = M2C_FIELD(var_r3_14, u8 *, 0xB);
                            var_r3_14 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_76) {

                            } else {
                                temp_r0_77 = M2C_FIELD(var_r3_14, u8 *, 0xB);
                                var_r3_14 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_77) {

                                } else {
                                    temp_r0_78 = M2C_FIELD(var_r3_14, u8 *, 0xB);
                                    var_r3_14 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_78) {

                                    } else {
                                        temp_r0_79 = M2C_FIELD(var_r3_14, u8 *, 0xB);
                                        var_r3_14 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_79) {

                                        } else {
                                            temp_r0_80 = M2C_FIELD(var_r3_14, u8 *, 0xB);
                                            var_r3_14 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_80) {

                                            } else {
                                                var_r3_14 += 0xB;
                                                var_ctr_13 -= 1;
                                                if (var_ctr_13 == 0) {
                                                    var_r3_14 = &lbl_8021CF38;
                                                } else {
                                                    goto loop_346;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((s8) M2C_FIELD(var_r3_14, u8 *, 2) != 0) {
                        fn_8003CE84((u32) &lbl_802B2900, temp_r31);
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 0x17U;
                        return;
                    }
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 0x15U;
                    return;
                }
            }
            break;
        case 19:                                    /* switch 1 */
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 8U) {
                fn_800AA0B8(&sp8);
                if (sp8 != 5) {

                } else if (((s32) M2C_FIELD(temp_r31, s32 *, 0x94) == 0) && (fn_8001AF34() == 0)) {
                    M2C_FIELD(temp_r31, s32 *, 0x94) = 1;
                    lbl_80386148 = 1;
                    M2C_FIELD(temp_r31, u32 *, 0x80) = fn_8005F470(temp_r31, (u32) (s8) M2C_FIELD(temp_r31, u8 *, 0x5A), 0U, 1U);
                    M2C_FIELD(temp_r31, u32 *, 0x78) = (u32) M2C_FIELD(M2C_FIELD(temp_r31, u32 *, 0x80), u32 *, 0);
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x14U;
                return;
            }
            break;
        case 20:                                    /* switch 1 */
            temp_r3_4 = M2C_FIELD(temp_r31, u32 *, 0x80);
            if (temp_r3_4 != 0) {
                if ((u32) M2C_FIELD(temp_r3_4, u32 *, 0) != (u32) M2C_FIELD(temp_r31, u32 *, 0x78)) {
                    M2C_FIELD(temp_r31, u32 *, 0x80) = 0U;
                    goto block_375;
                }
            } else {
block_375:
                if ((s8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x1A8) == 0) {
                    fn_800AA0B8(&sp8);
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 0x13U;
                    switch (sp8) {                  /* switch 9; irregular */
                    case 1:                         /* switch 9 */
                        fn_8001D398(7);
                        fn_800A9C40(5);
                        return;
                    case 7:                         /* switch 9 */
                        fn_8001D398(7);
                        fn_800A9C40(6);
                        return;
                    case 21:                        /* switch 9 */
                        fn_8001D398(7);
                        fn_800A9C40(0x14);
                        return;
                    case 28:                        /* switch 9 */
                        fn_8001D398(7);
                        fn_800A9C40(0x1B);
                        return;
                    default:                        /* switch 9 */
                        if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1E) != 0) {
                            fn_8003CE84((u32) &lbl_802B2900, temp_r31);
                            switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D)) { /* switch 10; irregular */
                            default:                /* switch 10 */
                                fn_8001B2C4();
                                M2C_FIELD(temp_r31, s32 *, 0x40) = 0x1E;
                                M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
                                return;
                            case 1:                 /* switch 10 */
                                fn_8001B2C4();
                                M2C_FIELD(temp_r31, s32 *, 0x40) = 0xD;
                                M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
                                return;
                            case 2:                 /* switch 10 */
                                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x17U;
                                return;
                            }
                        } else {
                            var_r3_15 = &lbl_8021CF38;
                            var_ctr_14 = 4;
loop_398:
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_15, u8 *, 0)) {

                            } else {
                                temp_r0_81 = M2C_FIELD(var_r3_15, u8 *, 0xB);
                                var_r3_15 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_81) {

                                } else {
                                    temp_r0_82 = M2C_FIELD(var_r3_15, u8 *, 0xB);
                                    var_r3_15 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_82) {

                                    } else {
                                        temp_r0_83 = M2C_FIELD(var_r3_15, u8 *, 0xB);
                                        var_r3_15 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_83) {

                                        } else {
                                            temp_r0_84 = M2C_FIELD(var_r3_15, u8 *, 0xB);
                                            var_r3_15 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_84) {

                                            } else {
                                                temp_r0_85 = M2C_FIELD(var_r3_15, u8 *, 0xB);
                                                var_r3_15 += 0xB;
                                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_85) {

                                                } else {
                                                    temp_r0_86 = M2C_FIELD(var_r3_15, u8 *, 0xB);
                                                    var_r3_15 += 0xB;
                                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_86) {

                                                    } else {
                                                        var_r3_15 += 0xB;
                                                        var_ctr_14 -= 1;
                                                        if (var_ctr_14 == 0) {
                                                            var_r3_15 = &lbl_8021CF38;
                                                        } else {
                                                            goto loop_398;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            if ((s8) M2C_FIELD(var_r3_15, u8 *, 2) != 0) {
                                fn_8003CE84((u32) &lbl_802B2900, temp_r31);
                                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x17U;
                                return;
                            }
                            M2C_FIELD(temp_r31, u32 *, 0x34) = 0x15U;
                            return;
                        }
                        break;
                    }
                }
            }
            break;
        case 21:                                    /* switch 1 */
            var_r4_4 = 0;
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 2) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != (u8) M2C_FIELD(((u8 *)&lbl_80223560 + ((s8) M2C_FIELD(temp_r31, u8 *, 0x5A) * 0x14)), u8 *, 5))) {
                var_r4_4 = 1;
            }
            M2C_FIELD(temp_r31, u8 *, 0x5B) = (u8) (var_r4_4 != 0);
            if ((s8) M2C_FIELD(temp_r31, u8 *, 0x5B) != 0) {
                fn_8003CE84((u32) &lbl_802B2900, temp_r31);
            }
            fn_8001D4C4();
            var_r3_16 = &lbl_8021CF38;
            var_r4_5 = 0;
            var_ctr_15 = 4;
loop_424:
            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_16, u8 *, 0)) {

            } else {
                temp_r0_87 = M2C_FIELD(var_r3_16, u8 *, 0xB);
                var_r3_16 += 0xB;
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_87) {

                } else {
                    temp_r0_88 = M2C_FIELD(var_r3_16, u8 *, 0xB);
                    var_r3_16 += 0xB;
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_88) {

                    } else {
                        temp_r0_89 = M2C_FIELD(var_r3_16, u8 *, 0xB);
                        var_r3_16 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_89) {

                        } else {
                            temp_r0_90 = M2C_FIELD(var_r3_16, u8 *, 0xB);
                            var_r3_16 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_90) {

                            } else {
                                temp_r0_91 = M2C_FIELD(var_r3_16, u8 *, 0xB);
                                var_r3_16 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_91) {

                                } else {
                                    temp_r0_92 = M2C_FIELD(var_r3_16, u8 *, 0xB);
                                    var_r3_16 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_92) {

                                    } else {
                                        var_r4_5 += 6;
                                        var_r3_16 += 0xB;
                                        var_ctr_15 -= 1;
                                        if (var_ctr_15 == 0) {
                                            var_r3_16 = &lbl_8021CF38;
                                        } else {
                                            goto loop_424;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            fn_8001D5B4((u32) (s8) M2C_FIELD(var_r3_16, u8 *, 1), var_r4_5, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C), ((s32)0), ((s32)0), ((s32)0));
            var_r3_17 = &lbl_8021CF38;
            var_ctr_16 = 4;
loop_441:
            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_17, u8 *, 0)) {

            } else {
                temp_r0_93 = M2C_FIELD(var_r3_17, u8 *, 0xB);
                var_r3_17 += 0xB;
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_93) {

                } else {
                    temp_r0_94 = M2C_FIELD(var_r3_17, u8 *, 0xB);
                    var_r3_17 += 0xB;
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_94) {

                    } else {
                        temp_r0_95 = M2C_FIELD(var_r3_17, u8 *, 0xB);
                        var_r3_17 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_95) {

                        } else {
                            temp_r0_96 = M2C_FIELD(var_r3_17, u8 *, 0xB);
                            var_r3_17 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_96) {

                            } else {
                                temp_r0_97 = M2C_FIELD(var_r3_17, u8 *, 0xB);
                                var_r3_17 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_97) {

                                } else {
                                    temp_r0_98 = M2C_FIELD(var_r3_17, u8 *, 0xB);
                                    var_r3_17 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_98) {

                                    } else {
                                        var_r3_17 += 0xB;
                                        var_ctr_16 -= 1;
                                        if (var_ctr_16 == 0) {
                                            var_r3_17 = &lbl_8021CF38;
                                        } else {
                                            goto loop_441;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            M2C_FIELD(temp_r31, u8 *, 0x5A) = (u8) M2C_FIELD(var_r3_17, u8 *, 1);
            M2C_FIELD(temp_r31, u32 *, 0x34) = 0xEU;
            return;
        case 22:                                    /* switch 1 */
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 7U) {
                fn_8003CE84((u32) &lbl_802B2900, temp_r31);
                fn_80107464();
                fn_80109004();
                fn_8010E7D8();
                fn_801050A4();
                fn_80114CD8();
                fn_801274A4();
                fn_8005760C();
                fn_80044770();
                fn_800714F8();
                fn_800956EC();
                fn_80127190();
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C) != 0) {
                    fn_8003CE84((u32) &lbl_802B2900, temp_r31);
                    switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C)) { /* switch 11; irregular */
                    case 2:                         /* switch 11 */
                        M2C_FIELD(temp_r31, s32 *, 0x40) = 1;
                        break;
                    case 3:                         /* switch 11 */
                        M2C_FIELD(temp_r31, s32 *, 0x40) = 2;
                        break;
                    default:                        /* switch 11 */
                        M2C_FIELD(temp_r31, s32 *, 0x40) = 0x1E;
                        break;
                    }
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
                    return;
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x17U;
                return;
            }
            break;
        case 23:                                    /* switch 1 */
            if (((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) && (fn_8001AFCC() == 0)) {
                fn_80107464();
                fn_80109004();
                fn_8010E7D8();
                fn_801050A4();
                fn_80114CD8();
                fn_801274A4();
                fn_8005760C();
                fn_80044770();
                fn_800714F8();
                fn_800956EC();
                fn_80127190();
                temp_r29_10 = M2C_FIELD(temp_r31, void **, 0x10);
                if ((M2C_UNK *) M2C_FIELD(temp_r29_10, M2C_UNK **, 0x88) == NULL) {
                    M2C_FIELD(temp_r29_10, M2C_UNK **, 0x88) = (int *) (fn_8001A938((s32) temp_r29_10, &lbl_80200B40, 0, NULL));
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x18U;
            case 24:                                /* switch 1 */
                if ((s8) M2C_FIELD(M2C_FIELD(lbl_80385B9C, void **, 0x88), u8 *, 0x54) == 0) {
                    switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1B)) { /* switch 12; irregular */
                    case 1:                         /* switch 12 */
                        spC = 1;
                        if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) != 2) {
                            if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) < 2) {
                                if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) < 0) {

                                } else {
                                    sp10 = 1;
                                }
                            }
                        } else {
                            sp10 = 2;
                        }
                        fn_8001A938((s32) temp_r31, (u8 *)&lbl_80200B40 + 0x64, 2, &spC);
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 0x19U;
                        return;
                    case 2:                         /* switch 12 */
                        spC = 0;
                        fn_8001A938((s32) temp_r31, (u8 *)&lbl_80200B40 + 0x64, 1, &spC);
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 0x19U;
                        return;
                    }
                }
            }
            break;
        case 25:                                    /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                temp_r29_11 = M2C_FIELD(temp_r31, void **, 0x10);
                var_r4_6 = M2C_FIELD(temp_r29_11, M2C_UNK **, 0x88);
                if (var_r4_6 != NULL) {
                    fn_8003CE84((u32) &lbl_802B2900, (u32) var_r4_6);
                    var_r4_6 = (M2C_UNK *) (u32) (u64) fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(temp_r29_11, M2C_UNK **, 0x88));
                    M2C_FIELD(temp_r29_11, M2C_UNK **, 0x88) = NULL;
                }
                switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1B)) { /* switch 13; irregular */
                case 1:                             /* switch 13 */
                    fn_8001D560();
                    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) != 0) {
                        fn_8001B2C4();
                        M2C_FIELD(temp_r31, s32 *, 0x40) = 0xB;
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
                        return;
                    }
                    var_r3_18 = &lbl_8021CF38;
                    var_r4_7 = 0;
                    var_ctr_17 = 4;
loop_498:
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_18, u8 *, 0)) {

                    } else {
                        temp_r0_99 = M2C_FIELD(var_r3_18, u8 *, 0xB);
                        var_r3_18 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_99) {

                        } else {
                            temp_r0_100 = M2C_FIELD(var_r3_18, u8 *, 0xB);
                            var_r3_18 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_100) {

                            } else {
                                temp_r0_101 = M2C_FIELD(var_r3_18, u8 *, 0xB);
                                var_r3_18 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_101) {

                                } else {
                                    temp_r0_102 = M2C_FIELD(var_r3_18, u8 *, 0xB);
                                    var_r3_18 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_102) {

                                    } else {
                                        temp_r0_103 = M2C_FIELD(var_r3_18, u8 *, 0xB);
                                        var_r3_18 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_103) {

                                        } else {
                                            temp_r0_104 = M2C_FIELD(var_r3_18, u8 *, 0xB);
                                            var_r3_18 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_104) {

                                            } else {
                                                var_r4_7 += 6;
                                                var_r3_18 += 0xB;
                                                var_ctr_17 -= 1;
                                                if (var_ctr_17 == 0) {
                                                    var_r3_18 = &lbl_8021CF38;
                                                } else {
                                                    goto loop_498;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    temp_r29_12 = M2C_FIELD(var_r3_18, u8 *, 9);
                    if ((s8) temp_r29_12 != 0) {
                        fn_80016FA8((s32) var_r3_18, var_r4_7, (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C));
                        fn_800C2E18((s32) temp_r31, (s32) (s8) temp_r29_12);
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 0x1AU;
                        return;
                    }
                    var_r3_19 = &lbl_8021CF38;
                    var_ctr_18 = 4;
loop_517:
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_19, u8 *, 0)) {

                    } else {
                        temp_r0_105 = M2C_FIELD(var_r3_19, u8 *, 0xB);
                        var_r3_19 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_105) {

                        } else {
                            temp_r0_106 = M2C_FIELD(var_r3_19, u8 *, 0xB);
                            var_r3_19 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_106) {

                            } else {
                                temp_r0_107 = M2C_FIELD(var_r3_19, u8 *, 0xB);
                                var_r3_19 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_107) {

                                } else {
                                    temp_r0_108 = M2C_FIELD(var_r3_19, u8 *, 0xB);
                                    var_r3_19 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_108) {

                                    } else {
                                        temp_r0_109 = M2C_FIELD(var_r3_19, u8 *, 0xB);
                                        var_r3_19 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_109) {

                                        } else {
                                            temp_r0_110 = M2C_FIELD(var_r3_19, u8 *, 0xB);
                                            var_r3_19 += 0xB;
                                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_110) {

                                            } else {
                                                var_r3_19 += 0xB;
                                                var_ctr_18 -= 1;
                                                if (var_ctr_18 == 0) {
                                                    var_r3_19 = &lbl_8021CF38;
                                                } else {
                                                    goto loop_517;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if ((s32) M2C_FIELD(var_r3_19, u8 *, 2) == 2) {
                        fn_8001B2C4();
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 0x1FU;
                        return;
                    }
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 0x1BU;
                    return;
                case 2:                             /* switch 13 */
                    switch ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1C)) { /* switch 14; irregular */
                    case 0:                         /* switch 14 */
                        fn_8001D83C((s32) &lbl_802995E0, (s32) var_r4_6, ((s32)0));
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 0xCU;
                        return;
                    default:                        /* switch 14 */
                        M2C_FIELD(temp_r31, s32 *, 0x40) = (s32) (s8) M2C_FIELD(&lbl_802995E0, u8 *, 0x1C);
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
                        return;
                    case 3:                         /* switch 14 */
                        M2C_FIELD(temp_r31, u32 *, 0x34) = 0U;
                        M2C_FIELD(temp_r31, s32 *, 0x40) = 0;
                        return;
                    }
                    break;
                }
            }
            break;
        case 26:                                    /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                var_r3_20 = &lbl_8021CF38;
                var_ctr_19 = 4;
loop_546:
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_20, u8 *, 0)) {

                } else {
                    temp_r0_111 = M2C_FIELD(var_r3_20, u8 *, 0xB);
                    var_r3_20 += 0xB;
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_111) {

                    } else {
                        temp_r0_112 = M2C_FIELD(var_r3_20, u8 *, 0xB);
                        var_r3_20 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_112) {

                        } else {
                            temp_r0_113 = M2C_FIELD(var_r3_20, u8 *, 0xB);
                            var_r3_20 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_113) {

                            } else {
                                temp_r0_114 = M2C_FIELD(var_r3_20, u8 *, 0xB);
                                var_r3_20 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_114) {

                                } else {
                                    temp_r0_115 = M2C_FIELD(var_r3_20, u8 *, 0xB);
                                    var_r3_20 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_115) {

                                    } else {
                                        temp_r0_116 = M2C_FIELD(var_r3_20, u8 *, 0xB);
                                        var_r3_20 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_116) {

                                        } else {
                                            var_r3_20 += 0xB;
                                            var_ctr_19 -= 1;
                                            if (var_ctr_19 == 0) {
                                                var_r3_20 = &lbl_8021CF38;
                                            } else {
                                                goto loop_546;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if ((s32) M2C_FIELD(var_r3_20, u8 *, 2) == 2) {
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 0x1CU;
                    return;
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x1BU;
                return;
            }
            break;
        case 27:                                    /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                if (((s32) M2C_FIELD(&lbl_802995E0, u8 *, 0x1B) == 1) && ((s32) M2C_FIELD(&lbl_802995E0, u8 *, 0x1D) == 1)) {
                    fn_8001B2C4();
                    M2C_FIELD(temp_r31, s32 *, 0x40) = 0xD;
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 4U;
                    return;
                }
                var_r3_21 = &lbl_8021CF38;
                var_ctr_20 = 4;
loop_570:
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) M2C_FIELD(var_r3_21, u8 *, 0)) {

                } else {
                    temp_r0_117 = M2C_FIELD(var_r3_21, u8 *, 0xB);
                    var_r3_21 += 0xB;
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_117) {

                    } else {
                        temp_r0_118 = M2C_FIELD(var_r3_21, u8 *, 0xB);
                        var_r3_21 += 0xB;
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_118) {

                        } else {
                            temp_r0_119 = M2C_FIELD(var_r3_21, u8 *, 0xB);
                            var_r3_21 += 0xB;
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_119) {

                            } else {
                                temp_r0_120 = M2C_FIELD(var_r3_21, u8 *, 0xB);
                                var_r3_21 += 0xB;
                                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_120) {

                                } else {
                                    temp_r0_121 = M2C_FIELD(var_r3_21, u8 *, 0xB);
                                    var_r3_21 += 0xB;
                                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_121) {

                                    } else {
                                        temp_r0_122 = M2C_FIELD(var_r3_21, u8 *, 0xB);
                                        var_r3_21 += 0xB;
                                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == (s8) temp_r0_122) {

                                        } else {
                                            var_r3_21 += 0xB;
                                            var_ctr_20 -= 1;
                                            if (var_ctr_20 == 0) {
                                                var_r3_21 = &lbl_8021CF38;
                                            } else {
                                                goto loop_570;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                temp_r4_6 = M2C_FIELD(var_r3_21, u8 *, 1);
                var_r5 = 0;
                var_r3_22 = &lbl_8021CF38;
                M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) = temp_r4_6;
                var_ctr_21 = 4;
loop_587:
                if ((s32) temp_r4_6 == (s8) M2C_FIELD(var_r3_22, u8 *, 0)) {

                } else {
                    temp_r0_123 = M2C_FIELD(var_r3_22, u8 *, 0xB);
                    var_r3_22 += 0xB;
                    if ((s32) temp_r4_6 == (s8) temp_r0_123) {

                    } else {
                        temp_r0_124 = M2C_FIELD(var_r3_22, u8 *, 0xB);
                        var_r3_22 += 0xB;
                        if ((s32) temp_r4_6 == (s8) temp_r0_124) {

                        } else {
                            temp_r0_125 = M2C_FIELD(var_r3_22, u8 *, 0xB);
                            var_r3_22 += 0xB;
                            if ((s32) temp_r4_6 == (s8) temp_r0_125) {

                            } else {
                                temp_r0_126 = M2C_FIELD(var_r3_22, u8 *, 0xB);
                                var_r3_22 += 0xB;
                                if ((s32) temp_r4_6 == (s8) temp_r0_126) {

                                } else {
                                    temp_r0_127 = M2C_FIELD(var_r3_22, u8 *, 0xB);
                                    var_r3_22 += 0xB;
                                    if ((s32) temp_r4_6 == (s8) temp_r0_127) {

                                    } else {
                                        temp_r0_128 = M2C_FIELD(var_r3_22, u8 *, 0xB);
                                        var_r3_22 += 0xB;
                                        if ((s32) temp_r4_6 == (s8) temp_r0_128) {

                                        } else {
                                            var_r5 += 6;
                                            var_r3_22 += 0xB;
                                            var_ctr_21 -= 1;
                                            if (var_ctr_21 == 0) {
                                                var_r3_22 = &lbl_8021CF38;
                                            } else {
                                                goto loop_587;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                M2C_FIELD(temp_r31, u8 *, 0x5A) = (u8) M2C_FIELD(var_r3_22, u8 *, 1);
                fn_8001D5B4((u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C), (u32) temp_r4_6, var_r5, ((s32)0), ((s32)0), ((s32)0));
                var_r5_2 = &lbl_8021CF38;
                M2C_FIELD(&lbl_802A2B60, s16 *, 0x148) = 0;
                var_r3_23 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C);
                var_ctr_22 = 4;
loop_604:
                if ((s32) var_r3_23 == (s8) M2C_FIELD(var_r5_2, u8 *, 0)) {

                } else {
                    temp_r0_129 = M2C_FIELD(var_r5_2, u8 *, 0xB);
                    var_r5_2 += 0xB;
                    if ((s32) var_r3_23 == (s8) temp_r0_129) {

                    } else {
                        temp_r0_130 = M2C_FIELD(var_r5_2, u8 *, 0xB);
                        var_r5_2 += 0xB;
                        if ((s32) var_r3_23 == (s8) temp_r0_130) {

                        } else {
                            temp_r0_131 = M2C_FIELD(var_r5_2, u8 *, 0xB);
                            var_r5_2 += 0xB;
                            if ((s32) var_r3_23 == (s8) temp_r0_131) {

                            } else {
                                temp_r0_132 = M2C_FIELD(var_r5_2, u8 *, 0xB);
                                var_r5_2 += 0xB;
                                if ((s32) var_r3_23 == (s8) temp_r0_132) {

                                } else {
                                    temp_r0_133 = M2C_FIELD(var_r5_2, u8 *, 0xB);
                                    var_r5_2 += 0xB;
                                    if ((s32) var_r3_23 == (s8) temp_r0_133) {

                                    } else {
                                        temp_r0_134 = M2C_FIELD(var_r5_2, u8 *, 0xB);
                                        var_r5_2 += 0xB;
                                        if ((s32) var_r3_23 == (s8) temp_r0_134) {

                                        } else {
                                            var_r5_2 += 0xB;
                                            var_ctr_22 -= 1;
                                            if (var_ctr_22 == 0) {
                                                var_r3_23 = (u8) &lbl_8021CF38;
                                                var_r5_2 = (M2C_UNK *) (u8) &lbl_8021CF38;
                                            } else {
                                                goto loop_604;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                temp_r29_13 = M2C_FIELD(var_r5_2, u8 *, 7);
                if ((s8) temp_r29_13 != 0) {
                    fn_80016FA8((s32) var_r3_23, (s32) &lbl_802A2B60, (s32) var_r5_2);
                    fn_800C2E18((s32) temp_r31, (s32) (s8) temp_r29_13);
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 7U;
                return;
            }
            break;
        case 28:                                    /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                temp_r29_14 = M2C_FIELD(temp_r31, void **, 0x10);
                if ((M2C_UNK *) M2C_FIELD(temp_r29_14, M2C_UNK **, 0x88) == NULL) {
                    M2C_FIELD(temp_r29_14, M2C_UNK **, 0x88) = (int *) (fn_8001A938((s32) temp_r29_14, &lbl_80200B40, 0, NULL));
                }
                M2C_FIELD(temp_r31, u32 *, 0x34) = 0x1DU;
            case 29:                                /* switch 1 */
                if ((s8) M2C_FIELD(M2C_FIELD(lbl_80385B9C, void **, 0x88), u8 *, 0x54) == 0) {
                    spC = 3;
                    fn_8001A938((s32) temp_r31, (u8 *)&lbl_80200B40 + 0x64, 2, &spC);
                    M2C_FIELD(temp_r31, u32 *, 0x34) = 0x1EU;
                    return;
                }
            }
            break;
        case 30:                                    /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                temp_r29_15 = M2C_FIELD(temp_r31, void **, 0x10);
                var_r4 = M2C_FIELD(temp_r29_15, M2C_UNK **, 0x88);
                if (var_r4 != NULL) {
                    fn_8003CE84((u32) &lbl_802B2900, (u32) var_r4);
                    /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret_2 = fn_8003CFD0((u32) &lbl_802B2900, (u32) M2C_FIELD(temp_r29_15, M2C_UNK **, 0x88));
                    var_r3 = temp_ret_2;
                    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_2;
                    M2C_FIELD(temp_r29_15, M2C_UNK **, 0x88) = NULL;
                }
                M2C_FIELD(temp_r31, s32 *, 0x34) = 0x1F;
            case 31:                                /* switch 1 */
                if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                    fn_80016FA8((s32) var_r3, (s32) var_r4, ((s32)0));
                    fn_800C2E18((s32) temp_r31, 9);
                    M2C_FIELD(temp_r31, s32 *, 0x34) = 0x20;
                    return;
                }
            }
            break;
        case 32:                                    /* switch 1 */
            if ((u16) M2C_FIELD(temp_r31, u16 *, 8) == 0) {
                M2C_FIELD(temp_r31, s32 *, 0x40) = 0x1E;
                M2C_FIELD(temp_r31, s32 *, 0x34) = 4;
            }
            break;
        }
    }
}
