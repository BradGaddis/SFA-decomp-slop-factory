#include "types.h"

M2C_UNK fn_80011CCC(M2C_UNK *, M2C_UNK *);          /* extern */
f32 fn_80013408(M2C_UNK *, M2C_UNK *);              /* extern */
M2C_UNK fn_8001475C(M2C_UNK *, void *);             /* extern */
M2C_UNK fn_80014854(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B8C60;
__declspec(section ".data") extern M2C_UNK lbl_802BCFE0;
extern u8 *lbl_80385190;
extern s32 lbl_80385194;
extern void *lbl_80385DD0;
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern f32 lbl_80385DDC;
extern s16 lbl_80385E2C;
extern u8 lbl_80385E3C[];
extern M2C_UNK (*lbl_80385E40)(void *, s32, M2C_UNK *, f32, f32);
extern s16 lbl_80385E68;
extern const f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern const f32 lbl_80387DF4;
extern f32 lbl_80387E0C;
extern f32 lbl_80387E14;
extern const f32 lbl_80387E18;
extern const f32 lbl_80387E40;
extern const f32 lbl_80387E44;
extern const f64 lbl_80387E50;
extern f32 lbl_80387EE4;

    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_spAC;
    extern M2C_UNK arg_spA8;
void fn_8006F414(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, void *arg_sp0, s16 arg_sp10, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, M2C_UNK arg_sp40, M2C_UNK arg_sp80, f32 arg_spA4, M2C_UNK arg_spB0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f3_8;
    f32 temp_ret;
    f32 var_f0;
    f32 var_f1_2;
    f32 var_f28;
    f32 var_f2;
    f32 var_f30;
    f32 var_f31;
    f64 var_f1;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r17_5;
    s16 temp_r3;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r4_3;
    s16 temp_r4_4;
    s16 var_r28;
    s16 var_r3;
    s16 var_r3_2;
    s16 var_r3_3;
    s16 var_r3_4;
    s32 temp_r16;
    s32 var_r15;
    s32 var_r20;
    s32 var_r21;
    s32 var_r22;
    s32 var_r25;
    s32 var_r26;
    s32 var_r27;
    s32 var_r29;
    s32 var_r30;
    u32 temp_r0_3;
    u32 temp_r3_2;
    u32 temp_r8;
    u32 temp_r9;
    u8 temp_r3_3;
    void *temp_r17;
    void *temp_r17_2;
    void *temp_r17_3;
    void *temp_r17_4;
    u8 *var_r31;
    void *temp_r24;

    u8 *sp;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x190 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    if ((void *) lbl_80385DD0 == NULL) {
        lbl_80385E40 = NULL;
        return;
    }
    temp_r24 = (void *) (M2C_FIELD(lbl_80385DD0, s32 *, 8) + (arg1 * 0x30));
    var_r31 = M2C_FIELD(temp_r24, void **, 0x14);
    if (var_r31 == NULL) {
        lbl_80385E40 = NULL;
        return;
    }
    temp_r16 = lbl_80385194;
    if (lbl_80385E2C & M2C_FIELD(temp_r24, s16 *, 8)) {
        lbl_80385E40 = NULL;
        return;
    }
    if (fn_80160E14((u32) M2C_FIELD(temp_r24, s16 *, 0), -1U, (u32) &arg_sp20) != 0) {
        temp_f1 = (arg_sp28 * arg_sp28) + ((arg_sp20 * arg_sp20) + (arg_sp24 * arg_sp24));
        ((s32)0);
        if (temp_f1 == (arg_sp2C * arg_sp2C)) {
            if (lbl_80387DEC == temp_f1) {
                var_f1 = lbl_80387E50;
            } else {
                var_f1 = (f64) temp_f1 * __frsqrte(temp_f1);
            }
            var_r26 = 1;
            arg_sp2C = (f32) ((f64) arg_sp2C + var_f1);
        } else {
            var_r26 = 0;
        }
        if (M2C_FIELD(temp_r24, s16 *, 8) & 8) {
            fn_8016106C((s32) M2C_FIELD(temp_r24, s16 *, 0), 3);
        }
        temp_f2 = M2C_FIELD(temp_r24, f32 *, 0x24);
        var_f30 = lbl_80385DD4 * temp_f2;
        if (temp_f2 > lbl_80387DE8) {
            var_f30 += lbl_80385DD8;
        }
        temp_r3 = M2C_FIELD(temp_r24, s16 *, 8);
        var_r27 = 0;
        if (temp_r3 & 0x20) {
            if (temp_r3 & 0x40) {
                if (temp_r16 >= 2) {
                    var_r27 = 1;
                }
            } else if (temp_r16 >= 4) {
                var_r27 = 3;
            } else if (temp_r16 >= 3) {
                var_r27 = 1;
            }
        }
        temp_r0 = M2C_FIELD(temp_r24, s16 *, 4);
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            fn_80014854(&arg_spB0);
            break;
        case 1:                                     /* switch 1 */
            arg_sp10 = 0;
            arg_sp10 = M2C_FIELD(lbl_80385190, s16 *, 0xE);
            arg_sp14 = 0;
            fn_800139B8((s32) &arg_spB0, (s32) &arg_sp10, (s32) M2C_FIELD(lbl_80385190, s16 *, 0x12), 0);
            break;
        case 2:                                     /* switch 1 */
            arg_sp10 = M2C_FIELD(lbl_80385190, s16 *, 0xC);
            arg_sp10 = M2C_FIELD(lbl_80385190, s16 *, 0xE);
            arg_sp14 = 0;
            fn_800139B8((s32) &arg_spB0, (s32) &arg_sp10, (s32) M2C_FIELD(lbl_80385190, s16 *, 0x12), 0);
            break;
        case 3:                                     /* switch 1 */
            arg_sp10 = (s16) ((s16) M2C_FIELD(lbl_80385190, s16 *, 0xC) >> 1);
            arg_sp10 = M2C_FIELD(lbl_80385190, s16 *, 0xE);
            arg_sp14 = 0;
            fn_800139B8((s32) &arg_spB0, (s32) &arg_sp10, (s32) M2C_FIELD(lbl_80385190, s16 *, 0x12), 0);
            break;
        default:                                    /* switch 1 */
            fn_8001475C(&arg_spB0, lbl_80385190 + 0x2C);
            break;
        }
        fn_80013408(&arg_sp80, &arg_spB0);
        fn_80162610((((u32) M2C_FIELD(temp_r24, s16 *, 8) >> 1U) & 1) ^ 1);
        var_r30 = 0;
        var_r15 = 0;
        var_r22 = 0;
loop_163:
        temp_r0_2 = M2C_FIELD(temp_r24, s16 *, 0x12);
        if (var_r30 < temp_r0_2) {
            temp_r3_2 = M2C_FIELD(temp_r24, u32 *, 0x20);
            if (temp_r3_2 != 0U) {
                var_r28 = M2C_FIELD(temp_r3_2 + var_r22, M2C_UNK *, 0);
            } else {
                var_r28 = temp_r0_2;
            }
            temp_r0_3 = M2C_FIELD(temp_r24, u32 *, 0x1C);
            if ((temp_r0_3 != 0U) && (fn_80068ABC(temp_r0_3 + var_r15, (s32) arg2, ((s32)0), ((s32)0)) == 0)) {
                var_r30 += var_r28;
                var_r15 += 0x10;
                var_r22 += 2;
                var_r31 += var_r28 * 0xC;
            } else {
                var_r20 = var_r30 * 0x30;
                var_r29 = 0;
                var_r21 = var_r30 * 6;
loop_161:
                if (var_r29 < var_r28) {
                    if (var_r30 & var_r27) {
                        var_r31 += 0xC;
                        var_r30 += 1;
                        var_r21 += 6;
                        var_r20 += 0x30;
                    } else if (((u32) lbl_80385E3C != 0U) && ((u8) M2C_FIELD(lbl_80385E3C + var_r30, M2C_UNK *, 0) == 0)) {
                        var_r31 += 0xC;
                        var_r30 += 1;
                        var_r21 += 6;
                        var_r20 += 0x30;
                    } else {
                        if (arg2 != 0) {
                            fn_80013454(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        } else {
                            arg_sp30 = M2C_FIELD(var_r31, f32 *, 0);
                            arg_sp34 = M2C_FIELD(var_r31, f32 *, 4);
                            arg_sp38 = M2C_FIELD(var_r31, f32 *, 8);
                        }
                        if (var_r26 != 0) {
                            var_f1_2 = M2C_BITWISE(f32, fn_80068C7C((u32) &arg_sp30, 0U, arg_sp2C, var_f30));
                        } else {
                            var_f1_2 = lbl_80387DEC;
                        }
                        var_f31 = var_f1_2;
                        ((s32)0);
                        if (var_f1_2 == lbl_80387DEC) {
                            temp_r8 = M2C_FIELD(temp_r24, u32 *, 0x18);
                            if (temp_r8 != 0U) {
                                temp_r0_4 = M2C_FIELD(temp_r24, s16 *, 4);
                                if (temp_r0_4 != 4) {
                                    if (temp_r0_4 < 4) {
                                        if (temp_r0_4 != 0) {
                                            if (temp_r0_4 < 0) {
                                                goto block_75;
                                            }
                                            if (!arg2) {
                                                arg_sp10 = M2C_FIELD(temp_r8 + var_r21, M2C_UNK *, 0);
                                                arg_sp10 = 0;
                                                arg_sp14 = M2C_FIELD(temp_r8 + (var_r21 + 4), M2C_UNK *, 0);
                                                fn_800139B8((s32) &arg_sp80, (s32) &arg_sp10, 2, (s32) var_r31);
                                                fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                            } else {
                                                fn_80013454(fn_80013408(&arg_sp80, &arg_spB0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                                arg_spA4 = arg_sp30;
                                                arg_spA8 = arg_sp34;
                                                arg_spAC = arg_sp38;
                                            }
                                        } else {
                                            if (M2C_FIELD(temp_r24, s16 *, 0xA) >= 0) {
                                                fn_8001475C(&arg_sp80, (u8 *)&lbl_802B8C60 + (*((u8 *)&lbl_802BCFE0 + (arg1 * 2)) * 0x30) + var_r20);
                                            } else {
                                                fn_800139B8((s32) &arg_sp80, temp_r8 + var_r21, 2, (s32) var_r31);
                                            }
                                            if (arg2 != 0) {
                                                fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                            }
                                        }
                                    } else if (temp_r0_4 != 6) {
                                        if (temp_r0_4 < 6) {
                                            if (arg2 == 0) {
                                                temp_r17 = lbl_80385190;
                                                arg_sp10 = M2C_FIELD(temp_r8 + var_r21, M2C_UNK *, 0);
                                                temp_f3 = M2C_FIELD(temp_r17, f32 *, 0);
                                                temp_r4 = M2C_FIELD(temp_r17, s16 *, 0xE);
                                                var_r3 = fn_8015F1BC(temp_f3 - arg_sp30, M2C_FIELD(temp_r17, f32 *, 8) - arg_sp38, temp_f3) - temp_r4;
                                                if (var_r3 < -0x4000) {
                                                    var_r3 = -0x4000;
                                                } else if (var_r3 > 0x4000) {
                                                    var_r3 = 0x4000;
                                                }
                                                temp_f3_2 = M2C_FIELD(temp_r17, f32 *, 0x3C);
                                                arg_sp10 = (s16) ((temp_f3_2 * ((f32) var_r3 * temp_f3_2)) + (f32) temp_r4);
                                                arg_sp14 = (int) (*(M2C_FIELD(temp_r24, u8 ***, 0x18) + (var_r21 + 4)));
                                                fn_800139B8((s32) &arg_sp80, (s32) &arg_sp10, 2, (s32) var_r31);
                                            } else {
                                                fn_80013454(fn_80013408(&arg_sp80, &arg_spB0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                                arg_spA4 = arg_sp30;
                                                arg_spA8 = arg_sp34;
                                                arg_spAC = arg_sp38;
                                            }
                                        } else {
                                            goto block_75;
                                        }
                                    } else if (arg2 == 0) {
                                        temp_r17_2 = lbl_80385190;
                                        arg_sp10 = M2C_FIELD(temp_r17_2, s16 *, 0xC);
                                        temp_f3_3 = M2C_FIELD(temp_r17_2, f32 *, 0);
                                        temp_r4_2 = M2C_FIELD(temp_r17_2, s16 *, 0xE);
                                        var_r3_2 = fn_8015F1BC(temp_f3_3 - arg_sp30, M2C_FIELD(temp_r17_2, f32 *, 8) - arg_sp38, temp_f3_3) - temp_r4_2;
                                        if (var_r3_2 < -0x4000) {
                                            var_r3_2 = -0x4000;
                                        } else if (var_r3_2 > 0x4000) {
                                            var_r3_2 = 0x4000;
                                        }
                                        temp_f3_4 = M2C_FIELD(temp_r17_2, f32 *, 0x3C);
                                        arg_sp14 = 0;
                                        arg_sp10 = (s16) ((temp_f3_4 * ((f32) var_r3_2 * temp_f3_4)) + (f32) temp_r4_2);
                                        fn_800139B8((s32) &arg_spB0, (s32) &arg_sp10, 4, 0);
                                        temp_r9 = M2C_FIELD(temp_r24, u32 *, 0x18);
                                        arg_sp10 = M2C_FIELD(temp_r9 + var_r21, M2C_UNK *, 0);
                                        arg_sp10 = 0;
                                        arg_sp14 = M2C_FIELD(temp_r9 + (var_r21 + 4), M2C_UNK *, 0);
                                        fn_800139B8((s32) &arg_sp80, (s32) &arg_sp10, 2, (s32) var_r31);
                                        fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                    } else {
                                        fn_80013454(fn_80013408(&arg_sp80, &arg_spB0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                        arg_spA4 = arg_sp30;
                                        arg_spA8 = arg_sp34;
                                        arg_spAC = arg_sp38;
                                    }
                                } else {
block_75:
                                    temp_f1_2 = fn_80013408(&arg_sp80, &arg_spB0);
                                    if (arg2 != 0) {
                                        fn_80013454(temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                        arg_spA4 = arg_sp30;
                                        arg_spA8 = arg_sp34;
                                        arg_spAC = arg_sp38;
                                    } else {
                                        arg_spA4 = M2C_FIELD(var_r31, f32 *, 0);
                                        arg_spA8 = M2C_FIELD(var_r31, f32 *, 4);
                                        arg_spAC = M2C_FIELD(var_r31, f32 *, 8);
                                    }
                                }
                            } else {
                                temp_r0_5 = M2C_FIELD(temp_r24, s16 *, 4);
                                switch (temp_r0_5) { /* switch 2; irregular */
                                default:            /* switch 2 */
                                    if (arg2 != 0) {
                                        fn_80013454(var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                        arg_spA4 = arg_sp30;
                                        arg_spA8 = arg_sp34;
                                        arg_spAC = arg_sp38;
                                    } else {
                                        arg_spA4 = M2C_FIELD(var_r31, f32 *, 0);
                                        arg_spA8 = M2C_FIELD(var_r31, f32 *, 4);
                                        arg_spAC = M2C_FIELD(var_r31, f32 *, 8);
                                    }
                                    break;
                                case 5:             /* switch 2 */
                                    if (arg2 == 0) {
                                        temp_r17_3 = lbl_80385190;
                                        arg_sp10 = 0;
                                        temp_f3_5 = M2C_FIELD(temp_r17_3, f32 *, 0);
                                        temp_r4_3 = M2C_FIELD(temp_r17_3, s16 *, 0xE);
                                        var_r3_3 = fn_8015F1BC(temp_f3_5 - arg_sp30, M2C_FIELD(temp_r17_3, f32 *, 8) - arg_sp38, temp_f3_5) - temp_r4_3;
                                        if (var_r3_3 < -0x4000) {
                                            var_r3_3 = -0x4000;
                                        } else if (var_r3_3 > 0x4000) {
                                            var_r3_3 = 0x4000;
                                        }
                                        temp_f3_6 = M2C_FIELD(temp_r17_3, f32 *, 0x3C);
                                        arg_sp14 = 0;
                                        arg_sp10 = (s16) ((temp_f3_6 * ((f32) var_r3_3 * temp_f3_6)) + (f32) temp_r4_3);
                                        fn_800139B8((s32) &arg_sp80, (s32) &arg_sp10, 2, (s32) var_r31);
                                    } else {
                                        fn_80013454(fn_80013408(&arg_sp80, &arg_spB0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                        arg_spA4 = arg_sp30;
                                        arg_spA8 = arg_sp34;
                                        arg_spAC = arg_sp38;
                                    }
                                    break;
                                case 6:             /* switch 2 */
                                    if (arg2 == 0) {
                                        temp_r17_4 = lbl_80385190;
                                        arg_sp10 = M2C_FIELD(temp_r17_4, s16 *, 0xC);
                                        temp_f3_7 = M2C_FIELD(temp_r17_4, f32 *, 0);
                                        temp_r4_4 = M2C_FIELD(temp_r17_4, s16 *, 0xE);
                                        var_r3_4 = fn_8015F1BC(temp_f3_7 - arg_sp30, M2C_FIELD(temp_r17_4, f32 *, 8) - arg_sp38, temp_f3_7) - temp_r4_4;
                                        if (var_r3_4 < -0x4000) {
                                            var_r3_4 = -0x4000;
                                        } else if (var_r3_4 > 0x4000) {
                                            var_r3_4 = 0x4000;
                                        }
                                        temp_f3_8 = M2C_FIELD(temp_r17_4, f32 *, 0x3C);
                                        arg_sp14 = 0;
                                        arg_sp10 = (s16) ((temp_f3_8 * ((f32) var_r3_4 * temp_f3_8)) + (f32) temp_r4_4);
                                        fn_800139B8((s32) &arg_sp80, (s32) &arg_sp10, 4, (s32) var_r31);
                                    } else {
                                        fn_80013454(fn_80013408(&arg_sp80, &arg_spB0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                        arg_spA4 = arg_sp30;
                                        arg_spA8 = arg_sp34;
                                        arg_spAC = arg_sp38;
                                    }
                                    break;
                                }
                            }
                            if (var_r26 == 0) {
                                fn_80013454(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                var_f31 = M2C_BITWISE(f32, fn_80068C7C((u32) &arg_sp30, 0U, arg_sp2C, var_f30));
                            }
                            var_f0 = lbl_80387DEC;
                            temp_f2_2 = M2C_FIELD(temp_r24, f32 *, 0x2C);
                            ((s32)0);
                            if (var_f30 == var_f0) {
                                ((s32)0);
                                if (temp_f2_2 == var_f0) {
                                    var_f0 = lbl_80387DE8;
                                } else {
                                    if (lbl_80385DD4 > var_f0) {
                                        var_f2 = temp_f2_2 * __fres(lbl_80385DD4);
                                    } else {
                                        var_f2 = temp_f2_2 * lbl_80387E40;
                                    }
                                    if (var_f31 < var_f2) {
                                        var_f0 = lbl_80387DEC;
                                    } else if (var_f31 < (lbl_80387DF4 + var_f2)) {
                                        var_f0 = lbl_80387E44 * (var_f31 - var_f2);
                                    } else {
                                        var_f0 = lbl_80387DE8;
                                    }
                                }
                            } else {
                                ((s32)0);
                                if (temp_f2_2 == var_f0) {
                                    if (var_f31 < var_f0) {

                                    } else {
                                        ((s32)0);
                                        if (var_f31 == lbl_80387DE8) {

                                        } else {
                                            ((s32)0);
                                            if (var_f31 == lbl_80387E14) {
                                                var_f0 = lbl_80387E18 * (lbl_80387DE8 - var_f31);
                                            } else {
                                                var_f0 = lbl_80387DE8;
                                            }
                                        }
                                    }
                                } else {
                                    ((s32)0);
                                    if (var_f31 == temp_f2_2) {

                                    } else {
                                        ((s32)0);
                                        if (var_f31 == lbl_80387DE8) {

                                        } else if (var_f31 < (lbl_80387DF4 + temp_f2_2)) {
                                            var_f0 = lbl_80387E44 * (var_f31 - temp_f2_2);
                                        } else {
                                            ((s32)0);
                                            if (var_f31 == lbl_80387E14) {
                                                var_f0 = lbl_80387E0C * (lbl_80387DE8 - var_f31);
                                            } else {
                                                var_f0 = lbl_80387DE8;
                                            }
                                        }
                                    }
                                }
                            }
                            /* add `extern f32 fn_80068774(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            temp_ret = fn_80068774((s32) (s8) M2C_FIELD(temp_r24, u8 *, 0xE), (s32) (s8) M2C_FIELD(temp_r24, u8 *, 0xF), (s32) M2C_FIELD(temp_r24, s16 *, 0x10), var_r30);
                            var_f28 = farg0 * var_f0 * temp_ret;
                            var_r25 = 0;
                            if ((u32) lbl_80385E3C != 0U) {
                                temp_r3_3 = *(lbl_80385E3C + var_r30);
                                if (temp_r3_3 > 0x80U) {
                                    fn_8008ABF4((s32) &arg_spA4, (s32) (u32) M2C_BITWISE(u64, temp_ret), ((s32)0), ((s32)0), ((s32)0));
                                    var_r25 = 1;
                                } else {
                                    var_f28 *= (f32) temp_r3_3 * lbl_80387E40;
                                }
                            }
                            if (var_f28 > lbl_80387EE4) {
                                if (((M2C_UNK (*)(void *, s32, M2C_UNK *, f32, f32)) lbl_80385E40) != NULL) {
                                    lbl_80385E40(temp_r24, var_r30, &arg_sp80, var_f31, var_f28);
                                } else {
                                    temp_f1_3 = M2C_FIELD(temp_r24, f32 *, 0x28);
                                    if ((temp_f1_3 > lbl_80387DEC) && (((s32)0), ((var_f31 == temp_f1_3) != 0))) {
                                        fn_80016D70((s32) M2C_FIELD(temp_r24, s16 *, 2), (s32) &arg_sp80, ((s32)0));
                                    } else if ((M2C_FIELD(temp_r24, s16 *, 8) & 1) || (((s32)0), ((var_f31 == lbl_80385DDC) != 0)) || ((s16) !lbl_80385E68)) {
                                        fn_80016D70((s32) M2C_FIELD(temp_r24, s16 *, 0), (s32) &arg_sp80, ((s32)0));
                                    } else {
                                        temp_r17_5 = M2C_FIELD(temp_r24, s16 *, 0);
                                        fn_80011CCC(&arg_sp40, &arg_sp80);
                                        fn_8015D214((s32) &arg_sp40);
                                        fn_800A22B4((u32) temp_r17_5, var_f28, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                    }
                                }
                            }
                            if (var_r25 != 0) {
                                fn_8008ABB4();
                            }
                        }
                        var_r31 += 0xC;
                        var_r30 += 1;
                        var_r21 += 6;
                        var_r20 += 0x30;
                    }
                    var_r29 += 1;
                    goto loop_161;
                }
                var_r15 += 0x10;
                var_r22 += 2;
            }
            goto loop_163;
        }
        if (!(M2C_FIELD(temp_r24, s16 *, 8) & 0x10)) {
            fn_80177604();
            fn_801775E4();
        }
        lbl_80385E40 = NULL;
    }
}
