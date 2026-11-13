#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D7534(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D9878(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800DA6DC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800DC318(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800DF928(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D8DC(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018898C(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern f32 lbl_8025AD58;
__declspec(section ".data") extern f32 lbl_8025ADAC;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern "C" f32 lbl_803861C0;
extern "C" M2C_UNK lbl_803861C4;
extern "C" void *lbl_803861D8;
extern "C" void *lbl_803861DC;
extern "C" void *lbl_803861E0;
extern "C" M2C_UNK ********lbl_803861E4;
extern "C" void *lbl_80386AF0;
extern "C" const f32 lbl_803894F0;
extern "C" const f32 lbl_803894F4;
extern "C" const f32 lbl_8038952C;

extern "C" u32 fn_800DEEF0(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp94;
    f32 sp90;
    f32 sp8C;
    f32 sp88;
    f32 sp84;
    f32 sp80;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp8;
    f32 sp50;
    f32 sp44;
    f32 sp38;
    u8 *sp58;
    u8 *sp54;
    u8 *sp64;
    u8 *sp60;
    u8 *unksp36;
    u8 *unksp35;
    u8 *unksp37;
    u8 *sp4C;
    u8 *sp48;
    u8 *unksp31;
    u8 *unksp33;
    u8 *sp3C;
    u8 *unksp32;
    u8 *sp40;
    u8 *unksp2E;
    u8 *unksp2D;
    u8 *unksp2F;
    s32 sp34;                                       /* compiler-managed */
    s32 sp30;                                       /* compiler-managed */
    s32 sp2C;                                       /* compiler-managed */
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp5C;
    M2C_UNK ********var_r5;
    M2C_UNK ********var_r5_2;
    M2C_UNK ********var_r5_3;
    f32 *var_r3_3;
    f32 *var_r4_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f27;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f30;
    s16 var_r28;
    s32 *var_r3_6;
    s32 *var_r3_7;
    s32 *var_r3_8;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r26;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r4_13;
    s32 temp_r4_3;
    s32 temp_r4_8;
    s32 var_ctr;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_6;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s8 *temp_r3_3;
    s8 *temp_r4_10;
    s8 *temp_r4_11;
    s8 *temp_r4_4;
    s8 *temp_r4_5;
    s8 *temp_r4_6;
    s8 *temp_r4_9;
    s8 *temp_r5_2;
    s8 *temp_r5_3;
    s8 *temp_r5_4;
    s8 *temp_r5_5;
    s8 *temp_r6;
    s8 *temp_r6_2;
    s8 *temp_r6_3;
    s8 *temp_r6_4;
    s8 *var_r3_2;
    s8 temp_r0_2;
    s8 temp_r0_4;
    s8 temp_r3_6;
    u32 temp_r24;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_ret;
    u32 var_ctr_2;
    u32 var_ctr_5;
    u32 var_ctr_7;
    u32 var_r3;
    u32 var_r4;
    u32 var_r4_3;
    u32 var_r4_4;
    u8 temp_r4_12;
    u8 temp_r4_2;
    u8 temp_r4_7;
    u8 temp_r5;
    u8 var_r0;
    u8 var_r0_2;
    u8 var_r0_3;
    u8 var_r3_4;
    u8 var_r3_5;

    var_r3 = arg0;
    *((s32 *) &temp_r24) = var_r3;
    if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x71) == 4) {
        temp_f0 = M2C_FIELD(lbl_803861E0, f32 *, 0x68);
        var_f30 = lbl_803894F0;
        if (!(((u32) ((s32)0) >> 0x1EU) & 1)) {

        } else {
            temp_f1 = M2C_FIELD(temp_r24, f32 *, 0);
            ((s32)0);
            if (temp_f1 == temp_f0) {
                var_f30 = lbl_803894F4;
            } else {
                var_f30 = temp_f1 / temp_f0;
            }
        }
        var_r3_4 = 0;
        if (((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
            var_r3_4 = 1;
        }
        if (var_r3_4 != 0) {
            var_r3_5 = M2C_FIELD(temp_r24 + (M2C_FIELD(lbl_803861DC, u8 *, 0x55) + 9), M2C_UNK *, 0);
        } else {
            var_r3_5 = 0;
        }
        temp_r26 = var_r3_5 + 1;
        var_f28 = lbl_803894F4;
        if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x200) {
            var_f29 = var_f28 / (f32) temp_r26;
        } else {
            var_f29 = lbl_803894F0;
        }
        temp_f27 = lbl_803894F0;
        var_r3_3 = &lbl_8025AD58;
        temp_f31 = lbl_8038952C;
        var_r25 = 0;
loop_39:
        if (var_r25 < temp_r26) {
            fn_800DF928((u32) &sp5C, temp_r24, (u32) var_r25, var_f30, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_r5 = M2C_FIELD(lbl_803861DC, u8 *, 0x53);
            sp8C = sp5C;
            sp90 = (float)(u32) (sp60);
            sp94 = (float)(u32) (sp64);
            if (temp_r5 != 0) {
                var_f0 = M2C_FIELD(temp_r24 + temp_r5, M2C_UNK *, 0);
            } else {
                var_f0 = M2C_FIELD(lbl_803861D8, f32 *, 0xE8);
            }
            temp_f3 = temp_f31 * var_f0;
            temp_f2 = (f32) ((f64) sp8C * (f64) temp_f3);
            temp_f1_2 = (f32) ((f64) sp90 * (f64) temp_f3);
            sp8C = temp_f2;
            sp90 = temp_f1_2;
            sp94 = (f32) ((f64) sp94 * (f64) temp_f3);
            fn_800D9878((u32) &sp50, temp_r24, 0U, temp_f1_2, (f32)(temp_f2) , (f32)(temp_f3) , ((s32)0), ((s32)0), ((s32)0));
            sp80 = sp50;
            sp84 = (float)(u32) (sp54);
            sp88 = (float)(u32) (sp58);
            /* add `extern f32 fn_800DA6DC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_800DA6DC(temp_r24, (u32) &sp80);
            temp_r3 = temp_ret;
            temp_r4 = (u32) (u64) temp_ret;
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = sp80;
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = sp84;
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = sp88;
            fn_8015D8DC((s32) temp_r3, (s32) temp_r4, ((s32)0));
            fn_800D7534(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8018898C((s32) &lbl_802FA0B0, 0);
            var_r0 = 0;
            temp_r4_2 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
            if ((temp_r4_2 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
                var_r0 = 1;
            }
            if (var_r0 != 0) {
                temp_r4_3 = temp_r4_2 + 1;
                var_r6 = (var_r25 + *(temp_r24 + ((u8 *) M2C_FIELD((u32) lbl_803861DC, u8 ***, 0x55) + 8))) % temp_r4_3;
                if (temp_r4_3 <= 2) {
                    var_r3_6 = (int *) (temp_r24 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (var_r6 * 4)));
                } else {
                    var_r4 = (u32) var_r6 / 11U;
                    var_r5 = lbl_803861E4;
                    if (var_r6 >= 0xB) {
                        temp_r3_2 = (u32) var_r6 / 88;
                        temp_r0 = var_r4 * -0xB;
                        var_ctr = temp_r3_2;
                        if (temp_r3_2 != 0) {
                            do {
                                var_r5 = (int ********) (********var_r5);
                                var_ctr -= 1;
                            } while (var_ctr != 0);
                            var_r4 &= 7;
                            if (var_r4 != 0) {
                                goto block_29;
                            }
                        } else {
block_29:
                            var_ctr_2 = var_r4;
                            do {
                                var_r5 = (M2C_UNK ********) *var_r5;
                                var_ctr_2 -= 1;
                            } while (var_ctr_2 != 0);
                        }
                        var_r6 += temp_r0;
                    }
                    var_r3_6 = &M2C_FIELD(&var_r5[var_r6], s32 *, 0x9E);
                }
            } else {
                var_r3_6 = (int *) (temp_r24 + M2C_FIELD(lbl_803861DC, u8 *, 0x57));
            }
            sp34 = *var_r3_6;
            temp_r0_2 = (s8) ((f32)(u32) unksp37 * (lbl_803861C0 * var_f28));
            unksp37 = (unsigned char *) (temp_r0_2);
            if ((u32) (M2C_FIELD(&lbl_803861C4, s32 *, 0) + 0x10000) != -1U) {
                sp34 = (s8) ((s32) ((sp34 & 0xFF) * (u8) M2C_FIELD(&lbl_803861C4, s32 *, 0)) >> 8);
                unksp35 = (unsigned char *) ((s8) ((s32) ((u32) unksp35 * M2C_FIELD(&lbl_803861C4, u8 *, 1)) >> 8));
                unksp36 = (unsigned char *) ((s8) ((s32) ((u32) unksp36 * M2C_FIELD(&lbl_803861C4, u8 *, 2)) >> 8));
                unksp37 = (unsigned char *) ((s8) ((s32) ((temp_r0_2 & ~0xFFFFFF00) * M2C_FIELD(&lbl_803861C4, u8 *, 3)) >> 8));
            }
            temp_r6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            var_r3_3 = &lbl_8025ADAC;
            var_r4_2 = &lbl_8025AD58;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6 + 1);
            *temp_r6 = 0xB0;
            temp_r6_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_2 + 2);
            *temp_r6_2 = 0x15;
            var_ctr_3 = 0x15;
            do {
                temp_f0_2 = *var_r4_2;
                var_r4_2 += 4;
                temp_r5_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp28 = temp_f0_2;
                temp_f0_3 = *var_r3_3;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_2 + 4);
                var_r3_3 += 4;
                sp24 = temp_f0_3;
                *temp_r5_2 = sp28;
                sp20 = temp_f27;
                temp_r5_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_3 + 4);
                *temp_r5_3 = sp24;
                temp_r5_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_4 + 4);
                *temp_r5_4 = sp20;
                temp_r5_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_5 + 4);
                *temp_r5_5 = (s32) sp34;
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
            var_f28 -= var_f29;
            var_r25 += 1;
            goto loop_39;
        }
        return (u32) var_r3_3;
    }
    temp_f1_3 = M2C_FIELD(lbl_803861E0, f32 *, 0x6C);
    if (temp_f1_3 != lbl_803894F0) {
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) == 0) {
            var_r28 = 2;
        } else if (M2C_FIELD(temp_r24, u8 *, 4) & 4) {
            var_r3 = (u32) *(temp_r24 + (M2C_FIELD(lbl_803861DC, u8 ***, 0x55) + 9));
            var_r28 = var_r3 + 2;
        } else {
            var_r3 = (u32) *(temp_r24 + (M2C_FIELD(lbl_803861DC, u8 ***, 0x55) + 9));
            var_r28 = var_r3 + 1;
        }
        if (var_r28 > 1) {
            var_f27 = lbl_803894F4;
            if (M2C_FIELD(lbl_803861E0, u16 *, 0xA) & 0x200) {
                var_f26 = var_f27 / (f32) (var_r28 - 1);
            } else {
                var_f26 = lbl_803894F0;
            }
            var_r25_2 = 0;
            temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 1);
            *temp_r3_3 = 0xB0;
            var_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (var_r3_2 + 2);
            *var_r3_2 = var_r28;
loop_70:
            if (var_r25_2 < var_r28) {
                fn_800DC318((u32) &sp44, temp_r24, (u32) var_r25_2);
                var_r0_2 = 0;
                sp74 = sp44;
                temp_r4_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp1C = sp74;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_4 + 4);
                sp78 = (float)(u32) (sp48);
                *temp_r4_4 = sp1C;
                sp18 = sp78;
                temp_r4_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp7C = (float)(u32) (sp4C);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_5 + 4);
                *temp_r4_5 = sp18;
                sp14 = sp7C;
                temp_r4_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_6 + 4);
                *temp_r4_6 = sp14;
                temp_r4_7 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
                if ((temp_r4_7 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
                    var_r0_2 = 1;
                }
                if (var_r0_2 != 0) {
                    temp_r4_8 = temp_r4_7 + 1;
                    var_r6_2 = (var_r25_2 + *(temp_r24 + ((u8 *) M2C_FIELD((u32) lbl_803861DC, u8 ***, 0x55) + 8))) % temp_r4_8;
                    if (temp_r4_8 <= 2) {
                        var_r3_7 = (int *) (temp_r24 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (var_r6_2 * 4)));
                    } else {
                        var_r4_3 = (u32) var_r6_2 / 11U;
                        var_r5_2 = lbl_803861E4;
                        if (var_r6_2 >= 0xB) {
                            temp_r3_4 = (u32) var_r6_2 / 88;
                            temp_r0_3 = var_r4_3 * -0xB;
                            var_ctr_4 = temp_r3_4;
                            if (temp_r3_4 != 0) {
                                do {
                                    var_r5_2 = (int ********) (********var_r5_2);
                                    var_ctr_4 -= 1;
                                } while (var_ctr_4 != 0);
                                var_r4_3 &= 7;
                                if (var_r4_3 != 0) {
                                    goto block_62;
                                }
                            } else {
block_62:
                                var_ctr_5 = var_r4_3;
                                do {
                                    var_r5_2 = (M2C_UNK ********) *var_r5_2;
                                    var_ctr_5 -= 1;
                                } while (var_ctr_5 != 0);
                            }
                            var_r6_2 += temp_r0_3;
                        }
                        var_r3_7 = &M2C_FIELD(&var_r5_2[var_r6_2], s32 *, 0x9E);
                    }
                } else {
                    var_r3_7 = (int *) (temp_r24 + M2C_FIELD(lbl_803861DC, u8 *, 0x57));
                }
                sp30 = *var_r3_7;
                temp_r0_4 = (s8) ((f32)(u32) unksp33 * (lbl_803861C0 * var_f27));
                unksp33 = (unsigned char *) (temp_r0_4);
                if ((u32) (M2C_FIELD(&lbl_803861C4, s32 *, 0) + 0x10000) != -1U) {
                    sp30 = (s8) ((s32) ((u8) sp30 * (u8) M2C_FIELD(&lbl_803861C4, s32 *, 0)) >> 8);
                    unksp31 = (unsigned char *) ((s8) ((s32) ((u32) unksp31 * M2C_FIELD(&lbl_803861C4, u8 *, 1)) >> 8));
                    unksp32 = (unsigned char *) ((s8) ((s32) ((u32) unksp32 * M2C_FIELD(&lbl_803861C4, u8 *, 2)) >> 8));
                    unksp33 = (unsigned char *) ((s8) ((s32) ((temp_r0_4 & 0xFF) * M2C_FIELD(&lbl_803861C4, u8 *, 3)) >> 8));
                }
                var_f27 -= var_f26;
                var_r25_2 += 1;
                var_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (var_r3_2 + 4);
                *var_r3_2 = (s32) sp30;
                goto loop_70;
            }
            return (u32) var_r3_2;
        }
        /* Duplicate return node #90. Try simplifying control flow for better match */
        return var_r3;
    }
    temp_r6_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_3 + 1);
    *temp_r6_3 = 0xB8;
    temp_r6_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_4 + 2);
    *temp_r6_4 = 1;
    fn_800D9878((u32) &sp38, temp_r24, 0U, temp_f1_3, farg1, farg2, ((s32)0), ((s32)0), ((s32)0));
    var_r0_3 = 0;
    sp68 = sp38;
    temp_r4_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp10 = sp68;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_9 + 4);
    sp6C = (float)(u32) (sp3C);
    *temp_r4_9 = sp10;
    spC = sp6C;
    temp_r4_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp70 = (float)(u32) (sp40);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_10 + 4);
    *temp_r4_10 = spC;
    sp8 = sp70;
    temp_r4_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_11 + 4);
    *temp_r4_11 = sp8;
    temp_r4_12 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
    if ((temp_r4_12 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
        var_r0_3 = 1;
    }
    if (var_r0_3 != 0) {
        temp_r4_13 = temp_r4_12 + 1;
        var_r6_3 = *(temp_r24 + ((u8 *) M2C_FIELD((u32) lbl_803861DC, u8 ***, 0x55) + 8)) % temp_r4_13;
        if (temp_r4_13 <= 2) {
            var_r3_8 = (int *) (temp_r24 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (var_r6_3 * 4)));
        } else {
            var_r4_4 = (u32) var_r6_3 / 11U;
            var_r5_3 = lbl_803861E4;
            if (var_r6_3 >= 0xB) {
                temp_r3_5 = (u32) var_r6_3 / 88;
                temp_r0_5 = var_r4_4 * -0xB;
                var_ctr_6 = temp_r3_5;
                if (temp_r3_5 != 0) {
                    do {
                        var_r5_3 = (int ********) (********var_r5_3);
                        var_ctr_6 -= 1;
                    } while (var_ctr_6 != 0);
                    var_r4_4 &= 7;
                    if (var_r4_4 != 0) {
                        goto block_82;
                    }
                } else {
block_82:
                    var_ctr_7 = var_r4_4;
                    do {
                        var_r5_3 = (M2C_UNK ********) *var_r5_3;
                        var_ctr_7 -= 1;
                    } while (var_ctr_7 != 0);
                }
                var_r6_3 += temp_r0_5;
            }
            var_r3_8 = &M2C_FIELD(&var_r5_3[var_r6_3], s32 *, 0x9E);
        }
    } else {
        var_r3_8 = (int *) (temp_r24 + M2C_FIELD(lbl_803861DC, u8 *, 0x57));
    }
    sp2C = *var_r3_8;
    temp_r3_6 = (s8) ((f32)(u32) unksp2F * lbl_803861C0);
    unksp2F = (unsigned char *) (temp_r3_6);
    if ((u32) (M2C_FIELD(&lbl_803861C4, s32 *, 0) + 0x10000) != -1U) {
        sp2C = (s8) ((s32) ((u8) sp2C * (u8) M2C_FIELD(&lbl_803861C4, s32 *, 0)) >> 8);
        unksp2D = (unsigned char *) ((s8) ((s32) ((u32) unksp2D * M2C_FIELD(&lbl_803861C4, u8 *, 1)) >> 8));
        unksp2E = (unsigned char *) ((s8) ((s32) ((u32) unksp2E * M2C_FIELD(&lbl_803861C4, u8 *, 2)) >> 8));
        unksp2F = (unsigned char *) ((s8) ((s32) ((u8) temp_r3_6 * M2C_FIELD(&lbl_803861C4, u8 *, 3)) >> 8));
    }
    var_r3 = (u32) M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (var_r3 + 4);
    M2C_FIELD(var_r3, M2C_UNK *, 0) = (s32) sp2C;
    return var_r3;
}
