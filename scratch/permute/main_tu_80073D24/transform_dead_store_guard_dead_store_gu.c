#include "types.h"

extern M2C_UNK fn_8008D454();                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022B520;
__declspec(section ".data") extern M2C_UNK lbl_8022B830;
__declspec(section ".data") extern M2C_UNK lbl_802BD1A0;
extern u8 *lbl_80385190;
extern s32 lbl_80385194;
extern f32 lbl_80385B00;
extern void *lbl_80385DD0;
extern f32 lbl_80385DE0;
extern s32 lbl_80385EA8;
extern s32 lbl_80385EAC;
extern const f32 lbl_803880A0;
extern const f32 lbl_803880A4;
extern const f32 lbl_803880A8;
extern const f32 lbl_803880AC;
extern f32 lbl_803880B0;
extern const f32 lbl_803880B4;
extern const f32 lbl_803880B8;
extern f64 lbl_803880C0;
extern f32 lbl_803880C8;
extern const f32 lbl_803880CC;
extern f32 lbl_803880D0;
extern const f32 lbl_803880D4;
extern const f32 lbl_803880D8;
extern const f32 lbl_803880DC;
extern const f32 lbl_803880E0;

void fn_80073D24(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 __m2c_bw1;
    u8 sp_frame[480] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(M2C_UNK *)(sp_frame + 0x4C))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp8C (*(f32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(M2C_UNK *)(sp_frame + 0x70))
#define arg_spC0 (*(M2C_UNK *)(sp_frame + 0xA0))
#define arg_sp110 (*(s32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(s32 *)(sp_frame + 0xF4))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f19;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f0_3;
    f32 var_f19;
    f32 var_f1_3;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f27;
    f64 temp_f1;
    f64 temp_f1_4;
    f64 var_f0_2;
    f64 var_f1;
    f64 var_f1_2;
    s16 temp_r28;
    s16 temp_r28_2;
    s16 temp_r29;
    s32 temp_r14;
    s32 temp_r18;
    s32 temp_r18_2;
    s32 temp_r19;
    s32 var_r20;
    s32 var_r21;
    s32 var_r22;
    u32 temp_ret;
    u8 *temp_r17;
    u8 *temp_r23;
    u8 *temp_r24;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *var_r27;

    temp_r23 = (unsigned char *) (*((u8 *)&lbl_8022B520 + 0x310 + ((lbl_80385EAC * 0x10) + (arg1 * 4))));
    if ((temp_r23 != NULL) && (((s8) M2C_FIELD(temp_r23, u8 *, 0x3C) == 0) || ((s32) lbl_80385194 < 3))) {
        temp_r17 = (unsigned char *) (*((u8 *)&lbl_8022B520 + 0xA4 + (M2C_FIELD(temp_r23, s16 *, 0x1C) * 4)));
        fn_80177900(2U);
        temp_r18 = (lbl_80385194 - 1) & 3;
        fn_80019BE0();
        fn_80019A1C(0);
        if ((void *) lbl_80385DD0 != NULL) {
            fn_8008D454(&arg_sp10);
            fn_8001295C((s32) &arg_sp6C, (s32) &arg_sp10, 0);
            temp_f3 = (lbl_803880D4 * ((arg_sp8C * M2C_FIELD(lbl_80385190, f32 *, 0x4C)) + ((arg_sp84 * M2C_FIELD(lbl_80385190, f32 *, 0x44)) + (arg_sp88 * M2C_FIELD(lbl_80385190, f32 *, 0x48))))) + lbl_803880D4;
            temp_f2 = lbl_803880A4 - temp_f3;
            arg_sp38 = (M2C_FIELD(temp_r23, f32 *, 0x40) * temp_f2) + (M2C_FIELD(temp_r23, f32 *, 0x50) * temp_f3);
            arg_sp3C = (M2C_FIELD(temp_r23, f32 *, 0x44) * temp_f2) + (M2C_FIELD(temp_r23, f32 *, 0x54) * temp_f3);
            arg_sp40 = (M2C_FIELD(temp_r23, f32 *, 0x48) * temp_f2) + (M2C_FIELD(temp_r23, f32 *, 0x58) * temp_f3);
            arg_sp44 = (M2C_FIELD(temp_r23, f32 *, 0x4C) * temp_f2) + (M2C_FIELD(temp_r23, f32 *, 0x5C) * temp_f3);
            fn_80019C50(&arg_sp38);
            fn_80019808(NULL, (u8 *)&lbl_8022B520 + 0x528, (u8 *)&lbl_8022B520 + 0x510);
        }
        var_f27 = lbl_80385DE0 * (((lbl_803880D4 * (lbl_80385B00 - lbl_803880A4)) + lbl_803880A4) * (M2C_FIELD(temp_r23, f32 *, 0x18) * *((u8 *)&lbl_8022B520 + (temp_r18 * 4))));
        if (fn_8001CDA4() != 0) {
            var_f27 *= lbl_803880D8 * __fres(lbl_80385DE0);
        }
        arg_sp50 = lbl_803880A0;
        arg_sp54 = lbl_803880A0;
        arg_sp58 = lbl_803880A0;
        arg_sp5C = lbl_803880A4;
        fn_80160E14((u32) M2C_FIELD(temp_r23, s16 *, 0x1E), -1U, (u32) &arg_sp50);
        temp_f9 = M2C_FIELD(temp_r23, f32 *, 0);
        temp_f7 = M2C_FIELD(temp_r23, f32 *, 8);
        temp_r14 = (s32) ((M2C_FIELD(lbl_80385190, f32 *, 8) * __fres(temp_f7)) + lbl_803880DC) + 0xFFF0BDC1;
        temp_f26 = arg_sp5C + (temp_f9 + temp_f7);
        temp_f6 = var_f27 + temp_f26;
        temp_r19 = (s32) ((temp_f6 * __fres(temp_f9)) + lbl_803880A4);
        temp_r18_2 = (s32) ((M2C_FIELD(lbl_80385190, f32 *, 0) * __fres(temp_f9)) + lbl_803880DC) + 0xFFF0BDC1;
        arg_sp110 = (s32) ((temp_f6 * __fres(temp_f7)) + lbl_803880A4);
        fn_800139B8((s32) &arg_sp90, (s32) (temp_r23 + 0x34), 4, 0);
        temp_f22 = var_f27 + temp_f26;
        temp_r24 = (u8 *)&lbl_802BD1A0 + (arg1 * 0xC);
        temp_f24 = lbl_803880A0;
        var_r22 = -arg_sp110;
        arg_sp114 = -temp_r19;
loop_71:
        if (var_r22 <= arg_sp110) {
            var_r21 = arg_sp114;
loop_69:
            if (var_r21 <= temp_r19) {
                var_f20 = temp_f26;
                temp_r5 = lbl_80385190 + 0x2C;
                temp_f31 = (M2C_FIELD(temp_r23, f32 *, 0) * (f32) (var_r21 + temp_r18_2)) + M2C_FIELD(temp_r24, f32 *, 0);
                temp_f30 = M2C_FIELD(temp_r24, f32 *, 4);
                temp_f29 = (M2C_FIELD(temp_r23, f32 *, 8) * (f32) (var_r22 + temp_r14)) + M2C_FIELD(temp_r24, f32 *, 8);
                if (temp_f24 > temp_f26) {
                    var_f20 = -temp_f26;
                }
                temp_f0 = temp_f31 - M2C_FIELD(temp_r5, f32 *, 0x24);
                arg_sp2C = temp_f0;
                temp_f0_2 = temp_f30 - M2C_FIELD(temp_r5, f32 *, 0x28);
                arg_sp30 = temp_f0_2;
                temp_f2_2 = temp_f29 - M2C_FIELD(temp_r5, f32 *, 0x2C);
                arg_sp34 = temp_f2_2;
                temp_f21 = (temp_f2_2 * temp_f2_2) + ((temp_f0 * temp_f0) + (temp_f0_2 * temp_f0_2));
                if (temp_f21 > (temp_f22 * temp_f22)) {
                    var_f0 = lbl_803880B8;
                } else {
                    fn_80013160(&arg_sp2C, &arg_sp2C);
                    if (arg_sp34 > var_f20) {
                        var_f0 = lbl_803880B8;
                    } else {
                        temp_f1 = fabs(arg_sp34);
                        temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
                        temp_f3_2 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                        if (((f32) ((f64) temp_f3_2 * fabs(arg_sp2C)) > (f32) (((f64) temp_f4 * temp_f1) + (f64) var_f20)) || ((f32) ((f64) temp_f3_2 * fabs(arg_sp30)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4 * temp_f1)) + (f64) var_f20))) {
                            var_f0 = lbl_803880B8;
                        } else {
                            if (lbl_803880A0 == temp_f21) {
                                var_f1 = lbl_803880C0;
                            } else {
                                var_f1 = (f64) temp_f21 * __frsqrte(temp_f21);
                            }
                            var_f0 = (f32) (__fres(temp_f22) * var_f1);
                        }
                    }
                }
                if (var_f0 >= temp_f24) {
                    var_r27 = temp_r17;
                    var_r20 = 0;
loop_67:
                    if (var_r20 < (s16) M2C_FIELD(temp_r23, s16 *, 0x1C)) {
                        if (!(lbl_80385EA8 & (1 << var_r20))) {
                            temp_f3_3 = (M2C_FIELD(temp_r23, f32 *, 0) * M2C_FIELD(var_r27, f32 *, 0)) + temp_f31;
                            arg_sp60 = temp_f3_3;
                            arg_sp64 = (M2C_FIELD(temp_r23, f32 *, 4) * M2C_FIELD(var_r27, f32 *, 4)) + temp_f30;
                            temp_f2_3 = (M2C_FIELD(temp_r23, f32 *, 8) * M2C_FIELD(var_r27, f32 *, 8)) + temp_f29;
                            arg_sp68 = temp_f2_3;
                            temp_f19 = temp_f3_3 - M2C_FIELD(lbl_80385190, f32 *, 0);
                            temp_f20 = temp_f2_3 - M2C_FIELD(lbl_80385190, f32 *, 8);
                            temp_f2_4 = (temp_f19 * temp_f19) + (temp_f20 * temp_f20);
                            temp_r29 = fn_8015F1BC(temp_f19, temp_f20, temp_f3_3) - M2C_FIELD(M2C_FIELD(lbl_80385DD0, void **, 0x1C), s16 *, 0x16);
                            if (lbl_803880A0 == temp_f2_4) {
                                var_f0_2 = lbl_803880C0;
                            } else {
                                var_f0_2 = (f64) temp_f2_4 * __frsqrte(temp_f2_4);
                            }
                            temp_r28 = fn_8015F1BC((f32) var_f0_2, arg_sp64 - M2C_FIELD(lbl_80385190, f32 *, 4));
                            arg_sp18 = (s16) (M2C_FIELD(temp_r23, f32 *, 0x2C) * ((f32) temp_r28 * fn_8015EFD0((s32) temp_r29)));
                            arg_sp18 = M2C_FIELD(M2C_FIELD(lbl_80385DD0, void **, 0x1C), s16 *, 0x16);
                            arg_sp1C = (s16) (M2C_FIELD(temp_r23, f32 *, 0x30) * ((f32) temp_r28 * -fn_8015F068((s32) temp_r29)));
                            if ((s8) M2C_FIELD(temp_r23, u8 *, 0x3B) != 0) {
                                arg_sp18 += M2C_FIELD(lbl_80385190, s16 *, 0xE);
                            }
                            fn_800139B8((s32) &arg_spC0, (s32) &arg_sp18, 4, (s32) &arg_sp60);
                            fn_800134B4();
                            temp_r28_2 = *(temp_r23 + (((var_r20 * 2) & 6) + 0x1E));
                            if (temp_r28_2 > 0) {
                                arg_sp50 = lbl_803880A0;
                                arg_sp54 = lbl_803880A0;
                                arg_sp58 = lbl_803880A0;
                                arg_sp5C = lbl_803880A4;
                                __m2c_bw1 = (fn_80160E14((u32) temp_r28_2, -1U, (u32) &arg_sp50));
                                fn_80013454((*( f32 *)(void *)&__m2c_bw1));
                                var_f19 = arg_sp5C;
                                temp_f20_2 = var_f27 + var_f19;
                                temp_r5_2 = lbl_80385190 + 0x2C;
                                if (var_f19 < lbl_803880A0) {
                                    var_f19 = -var_f19;
                                }
                                temp_f1_2 = arg_sp60 - M2C_FIELD(temp_r5_2, f32 *, 0x24);
                                arg_sp20 = temp_f1_2;
                                temp_f1_3 = arg_sp64 - M2C_FIELD(temp_r5_2, f32 *, 0x28);
                                arg_sp24 = temp_f1_3;
                                temp_f3_4 = arg_sp68 - M2C_FIELD(temp_r5_2, f32 *, 0x2C);
                                arg_sp28 = temp_f3_4;
                                temp_f21_2 = (temp_f3_4 * temp_f3_4) + ((temp_f1_2 * temp_f1_2) + (temp_f1_3 * temp_f1_3));
                                if (temp_f21_2 > (temp_f20_2 * temp_f20_2)) {
                                    var_f20_2 = lbl_803880B8;
                                } else {
                                    fn_80013160(&arg_sp20, &arg_sp20);
                                    if (arg_sp28 > var_f19) {
                                        var_f20_2 = lbl_803880B8;
                                    } else {
                                        temp_f1_4 = fabs(arg_sp28);
                                        temp_f4_2 = M2C_FIELD(lbl_80385190, f32 *, 0x94);
                                        temp_f3_5 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                                        if (((f32) ((f64) temp_f3_5 * fabs(arg_sp20)) > (f32) (((f64) temp_f4_2 * temp_f1_4) + (f64) var_f19)) || ((f32) ((f64) temp_f3_5 * fabs(arg_sp24)) > (f32) (((f64) M2C_FIELD(lbl_80385190, f32 *, 0x20) * ((f64) temp_f4_2 * temp_f1_4)) + (f64) var_f19))) {
                                            var_f20_2 = lbl_803880B8;
                                        } else {
                                            if (lbl_803880A0 == temp_f21_2) {
                                                var_f1_2 = lbl_803880C0;
                                            } else {
                                                var_f1_2 = (f64) temp_f21_2 * __frsqrte(temp_f21_2);
                                            }
                                            var_f20_2 = (f32) (__fres(temp_f20_2) * var_f1_2);
                                        }
                                    }
                                }
                                if (var_f20_2 >= lbl_803880A0) {
                                    fn_8016106C((s32) temp_r28_2, 3);
                                    fn_80160D0C();
                                    if (var_f20_2 <= lbl_803880AC) {
                                        var_f1_3 = lbl_803880A0;
                                    } else {
                                        var_f1_3 = lbl_803880A4;
                                        if (var_f20_2 >= var_f1_3) {
                                            var_f1_3 = lbl_803880A0;
                                        } else if (var_f20_2 < lbl_803880C8) {
                                            var_f1_3 = lbl_803880B0 * (var_f20_2 - lbl_803880AC);
                                        } else if (var_f20_2 >= lbl_803880A8) {
                                            var_f1_3 = lbl_803880B4 * (var_f1_3 - var_f20_2);
                                        }
                                    }
                                    if (((s32) arg0 == 0xA) && ((s32) arg1 == 1)) {
                                        temp_f5 = lbl_803880E0 * arg_sp5C * lbl_803880C8;
                                        temp_f4_3 = lbl_803880CC + temp_f5;
                                        temp_f3_6 = lbl_803880D0 - temp_f5;
                                        if ((arg_sp68 > temp_f4_3) || (arg_sp68 < temp_f3_6)) {
                                            var_f0_3 = lbl_803880A4;
                                        } else if (arg_sp68 > (lbl_803880A8 * temp_f4_3)) {
                                            var_f0_3 = ((lbl_803880B4 * (arg_sp68 / temp_f4_3)) + lbl_803880A4) - lbl_803880B4;
                                        } else if (arg_sp68 < (lbl_803880A8 * temp_f3_6)) {
                                            var_f0_3 = ((lbl_803880B4 * (arg_sp68 / temp_f3_6)) + lbl_803880A4) - lbl_803880B4;
                                        } else {
                                            var_f0_3 = lbl_803880A0;
                                        }
                                        var_f1_3 *= var_f0_3;
                                    }
                                    if (var_f1_3 > lbl_803880A0) {
                                        fn_80016D70((s32) temp_r28_2, (s32) &arg_spC0);
                                    }
                                }
                            }
                        }
                        var_r27 += 0xC;
                        var_r20 += 1;
                        goto loop_67;
                    }
                }
                var_r21 += 1;
                goto loop_69;
            }
            var_r22 += 1;
            goto loop_71;
        }
        fn_80177604();
        fn_801775E4();
        temp_ret = fn_80177900(2U);
        fn_800198B8(temp_ret, (s32) (u32) (u64) temp_ret);
        fn_80019B90();
    }
}

u32 fn_800746BC(f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK *var_r29;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f30;
    f32 temp_ret;
    s16 temp_r26;
    s32 var_r27;
    s32 var_r30;
    u8 *temp_r28;
    u8 *var_r3;

    var_r3 = lbl_80385DD0;
    if (var_r3 != NULL) {
        var_r29 = &lbl_802BD1A0;
        var_r27 = 0;
        temp_r26 = M2C_FIELD(M2C_FIELD(var_r3, void **, 0x1C), s16 *, 0x16);
        var_r30 = 0;
        do {
            var_r3 = (u8 *)&lbl_8022B830 + (lbl_80385EAC * 0x10);
            temp_r28 = (unsigned char *) (*(var_r3 + var_r30));
            if (temp_r28 != NULL) {
                temp_f30 = fn_8015F068((s32) temp_r26);
                temp_ret = fn_8015EFD0((s32) temp_r26);
                var_r3 = (*( void * *)(void *)&(temp_ret));
                M2C_FIELD(var_r29, f32 *, 0) = (f32) ((farg0 * (M2C_FIELD(temp_r28, f32 *, 0x28) * temp_f30)) + M2C_FIELD(var_r29, f32 *, 0));
                if (M2C_FIELD(var_r29, f32 *, 0)) M2C_FIELD(var_r29, f32 *, 8) = (f32) ((farg0 * (M2C_FIELD(temp_r28, f32 *, 0x28) * temp_ret)) + M2C_FIELD(var_r29, f32 *, 8));
                temp_f1 = M2C_FIELD(var_r29, f32 *, 0);
                if (temp_f1 < lbl_803880A0) {
                    M2C_FIELD(var_r29, f32 *, 0) = (f32) (temp_f1 + M2C_FIELD(temp_r28, f32 *, 0));
                } else {
                    temp_f0 = M2C_FIELD(temp_r28, f32 *, 0);
                    if (temp_f1 > temp_f0) {
                        M2C_FIELD(var_r29, f32 *, 0) = (f32) (temp_f1 - temp_f0);
                    }
                }
                temp_f1_2 = M2C_FIELD(var_r29, f32 *, 8);
                if (temp_f1_2 < lbl_803880A0) {
                    M2C_FIELD(var_r29, f32 *, 8) = (f32) (temp_f1_2 + M2C_FIELD(temp_r28, f32 *, 8));
                } else {
                    temp_f0_2 = M2C_FIELD(temp_r28, f32 *, 8);
                    if (temp_f1_2 > temp_f0_2) {
                        M2C_FIELD(var_r29, f32 *, 8) = (f32) (temp_f1_2 - temp_f0_2);
                    }
                }
            }
            var_r27 += 1;
            var_r29 += 0xC;
            var_r30 += 4;
        } while (var_r27 < 4);
    }
    return (u32) var_r3;
}
