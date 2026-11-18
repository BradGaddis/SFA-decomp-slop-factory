#include "types.h"

typedef struct S_auto_fn_800355F8_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    u8 pad_010[0x30];
    f32 f_040;
    f32 f_044;
    u8 pad_048[0x14];
    f32 f_05C;
    u8 pad_060[0x8];
    s32 f_068;
    u8 pad_06C[0x4];
    f32 f_070;
    f32 f_074;
    f32 f_078;
    f32 f_07C;
    u8 pad_080[0x66];
    u8 f_0E6;
} S_auto_fn_800355F8_text_0;
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern void * fn_8001DA20();
extern void * fn_80025BE4();
extern void fn_8002045C();
extern void fn_80036DFC();
extern void fn_8009145C();
extern void fn_80091A44();
extern void fn_8015D1C4();
extern void fn_8016F89C();
extern void fn_80176FD8();
extern const f32 lbl_8038736C;
extern const f32 lbl_80387370;
extern const f32 lbl_80387380;
extern const f32 lbl_80387394;
extern const f32 lbl_80387398;
extern const f32 lbl_8038739C;
extern const f32 lbl_803873A0;
extern const f32 lbl_803873A4;
extern const f32 lbl_803873A8;
extern const f32 lbl_803873AC;
extern const f32 lbl_803873B0;
extern const f32 lbl_803873B4;
extern const f32 lbl_803873D0;
extern const f32 lbl_803873D4;
extern const f32 lbl_803873EC;
extern const f64 lbl_80387360;
extern const f64 lbl_80387378;
extern f32 lbl_80385AF8;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern f32 lbl_80385CF8;
extern f32 lbl_80385CFC;
extern s32 lbl_80385AF4;
extern s32 lbl_80385B14;
extern s32 lbl_80385CF0;
extern s32 lbl_80385CF4;
extern u8 lbl_8020A378[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern u8 lbl_802B25B0[];
extern u8 lbl_802B27B0[];
extern u8 lbl_80385D04;

void fn_800355F8(S_auto_fn_800355F8_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    f32 __m2c_bw1;
    u8 sp_frame[320] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0x20))
#define arg_sp4 (*(f32 *)(sp_frame - 0x1C))
#define arg_sp8 (*(f32 *)(sp_frame - 0x18))
#define arg_spC (*(f32 *)(sp_frame - 0x14))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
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
#define arg_sp5C (*(M2C_UNK *)(sp_frame + 0x3C))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_spAC (*(M2C_UNK *)(sp_frame + 0x8C))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))

    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f4;
    f32 var_f6;
    s16 temp_r8;
    s16 temp_r8_2;
    s16 var_r0;
    s32 temp_r0_2;
    s32 temp_r0_5;
    s32 temp_r27;
    s32 var_r20;
    s32 var_r25;
    s32 var_r28;
    s32 var_r28_2;
    u32 *temp_r3_5;
    u32 temp_r0;
    u32 temp_r0_4;
    u32 temp_r3_3;
    u32 temp_r3_7;
    u8 *var_r0_2;
    u8 *var_r0_3;
    u8 *var_r26;
    u8 *var_r4;
    u8 *var_r4_3;
    u8 temp_r0_3;
    u8 temp_r4;
    u8 temp_r5;
    u8 temp_r9;
    u8 var_r4_2;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_4;
    u8 *temp_r3_6;
    u8 *temp_r3_8;
    u8 *temp_r5_2;
    u8 *var_r29;

    temp_r27 = lbl_80385B14;
    if (temp_r27 >= 0) {
        if (temp_r27 >= 4) {
            return;
        }
        fn_80176FD8((f32 *) &lbl_80385CF0, (f32 *) &lbl_80385CF4, &lbl_80385CF8, &lbl_80385CFC, NULL, NULL);
        temp_f2 = lbl_80385CF8 / lbl_803873D0;
        temp_f1 = lbl_80385CFC / lbl_803873D4;
        lbl_80385CE8 = temp_f2;
        lbl_80385CEC = temp_f1;
        lbl_80385CEC = temp_f1 * (temp_f2 / temp_f1);
        fn_8015D1C4();
        var_r29 = lbl_802B27B0 + (temp_r27 * 0x50);
        var_r28 = 0;
        do {
            temp_r3 = M2C_FIELD(var_r29, void **, 0);
            if (temp_r3 != NULL) {
                if ((u32) M2C_FIELD(temp_r3, u32 *, 0) != (u32) M2C_FIELD(var_r29, u32 *, 4)) {
                    M2C_FIELD(var_r29, void **, 0) = NULL;
                    M2C_FIELD(var_r29, u32 *, 4) = 0U;
                    M2C_FIELD(var_r29, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
                    M2C_FIELD(var_r29, s16 *, 0xC) = 0;
                    M2C_FIELD(var_r29, s16 *, 0xA) = 0;
                    M2C_FIELD(var_r29, u8 *, 0x12) = 0xFFU;
                    M2C_FIELD(var_r29, s8 *, 0x13) = 0;
                } else if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) == 1) && (M2C_FIELD(temp_r3, u8 *, 5) & 8) && (temp_r5 = M2C_FIELD(temp_r3, u8 *, 0xE6), ((temp_r5 < 4U) != 0))) {
                    if (*lbl_802A2E54 & 1) {
                        var_r0 = M2C_FIELD((lbl_802A2B60 + (temp_r5 * 0x48)), s16 *, 0x18);
                    } else {
                        var_r0 = M2C_FIELD((lbl_802A2B60 + (temp_r5 * 0x48)), s16 *, 0x1C);
                    }
                    if (var_r0 <= 0) {
                        M2C_FIELD(var_r29, void **, 0) = NULL;
                        M2C_FIELD(var_r29, u32 *, 4) = 0U;
                        M2C_FIELD(var_r29, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
                        M2C_FIELD(var_r29, s16 *, 0xC) = 0;
                        M2C_FIELD(var_r29, s16 *, 0xA) = 0;
                        M2C_FIELD(var_r29, u8 *, 0x12) = 0xFFU;
                        M2C_FIELD(var_r29, s8 *, 0x13) = 0;
                    } else {
                        goto block_15;
                    }
                } else {
block_15:
                    temp_r3_2 = fn_80025BE4((u32) temp_r3);
                    if (temp_r3_2 != NULL) {
                        var_r0_2 = temp_r3_2 + 0x40;
                    } else {
                        var_r0_2 = NULL;
                    }
                    var_r4 = var_r0_2;
                    if (var_r0_2 == NULL) {
                        var_r4 = lbl_802A2B50;
                    }
                    fn_8002045C((u32) &arg_sp50, (u32) var_r4);
                    if ((arg_sp50 < lbl_80387370) || (arg_sp50 >= lbl_803873D0) || (arg_sp54 < lbl_80387370) || (arg_sp54 >= lbl_803873EC) || (arg_sp58 < lbl_80387370)) {
                        M2C_FIELD(var_r29, void **, 0) = NULL;
                    } else {
                        M2C_FIELD(var_r29, s16 *, 0xA) = (s16) arg_sp50;
                        M2C_FIELD(var_r29, s16 *, 0xC) = (s16) arg_sp54;
                        temp_r8 = M2C_FIELD(var_r29, s16 *, 8);
                        temp_f5 = lbl_80387398 * (f32) lbl_80385AF4;
                        temp_r9 = M2C_FIELD(var_r29, u8 *, 0x12);
                        var_f4 = lbl_80387380;
                        if ((f32) temp_r8 < (temp_f5 * lbl_8038739C)) {
                            var_f4 = (lbl_80387394 * (f32) temp_r8) / temp_f5;
                        }
                        M2C_STRUCT_COPY((s32) &arg_spAC + 4, (s32) (lbl_8020A378 - 4) + 4, 0x50);
                        if ((s32) temp_r9 < 4) {
                            temp_r3_3 = (u32) temp_r8 >> 0x1FU;
                            temp_r0 = (temp_r8 << 0x1D) - temp_r3_3;
                            temp_r0_2 = ((temp_r0 << 3) | (temp_r0 >> 0x1DU)) + temp_r3_3;
                            if (temp_r0_2 < 4) {
                                if (temp_r0_2 < 2) {
                                    goto block_34;
                                }
                                arg0->f_070 = lbl_80387380;
                                arg0->f_074 = lbl_80387380;
                                arg0->f_078 = lbl_80387380;
                                arg0->f_07C = lbl_80387380;
                            } else if ((temp_r0_2 >= 8) || (temp_r0_2 < 6)) {
block_34:
                                temp_r3_4 = (unsigned char *)(&arg_spB0 + (temp_r9 * 0x10));
                                arg0->f_070 = M2C_FIELD(temp_r3_4, f32 *, 0);
                                arg0->f_074 = M2C_FIELD(temp_r3_4, f32 *, 4);
                                arg0->f_078 = M2C_FIELD(temp_r3_4, f32 *, 8);
                                arg0->f_07C = M2C_FIELD(temp_r3_4, f32 *, 0xC);
                            } else {
                                arg0->f_070 = lbl_80387370;
                                arg0->f_074 = lbl_80387370;
                                arg0->f_078 = lbl_80387370;
                                arg0->f_07C = lbl_80387380;
                            }
                        } else {
                            if (temp_r8 & 1) {
                                var_f0 = lbl_803873A0;
                            } else {
                                var_f0 = lbl_803873A4;
                            }
                            arg0->f_074 = var_f0;
                        }
                        temp_f29 = (lbl_80387380 - var_f4) * lbl_803873B4;
                        var_r25 = 0;
                        arg0->f_07C = (var_f4 * lbl_803873AC) + lbl_803873A8;
                        arg0->f_068 = (s32) (lbl_803873B0 * var_f4);
                        temp_f2_2 = arg0->f_05C;
                        temp_f30 = -((temp_f2_2 * lbl_80385CEC) + temp_f29);
                        temp_f29_2 = (temp_f2_2 * lbl_80385CE8) + temp_f29;
                        do {
                            arg0->f_040 = (temp_f29_2 * fn_8015F068(arg0->f_068)) + (f32) (s16) arg_sp50;
                            arg0->f_044 = (temp_f30 * fn_8015EFD0(arg0->f_068)) + (f32) (s16) arg_sp54;
                            fn_8016F89C(&arg0->f_040);
                            var_r25 += 1;
                            arg0->f_068 += 0x4000;
                        } while (var_r25 < 4);
                        if ((s16) M2C_FIELD(var_r29, s16 *, 8) == (s16) (lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C)) {
                            if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) == 1) {
                                fn_80091A44(temp_r27, 0xA1, 0, 0, 0, lbl_80387380, lbl_80387370);
                            } else if (fn_8001DA20((u32) temp_r27, (u32) &arg_sp40) != NULL) {
                                fn_8009145C(0xA1, (s32) &arg_sp40, 0, 0, lbl_80387380, lbl_80387370);
                            }
                        }
                    }
                }
            }
            var_r28 += 1;
            var_r29 += 0x14;
        } while (var_r28 < 4);
        var_r28_2 = 0;
        arg_sp10 = 0;
        arg_sp10 = 0;
        var_r26 = lbl_802B25B0;
        (*( s16 *)(void *)&(arg_sp10)) = 0;
        (*( s8 *)(void *)&(arg_sp10)) = 0;
        do {
            if (((u32 *) M2C_FIELD(var_r26, u32 **, 0) != NULL) && ((var_r4_2 = M2C_FIELD(var_r26, u8 *, 0x10), ((temp_r27 == (s32) var_r4_2) != 0)) || (temp_r27 == (s32) M2C_FIELD(var_r26, u8 *, 0x11)))) {
                if (temp_r27 == (s32) var_r4_2) {
                    var_r4_2 = M2C_FIELD(var_r26, u8 *, 0x11);
                }
                if ((s16) M2C_FIELD(var_r26, s16 *, 0x12) == (s16) (lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C)) {
                    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) == 1) {
                        fn_80091A44(temp_r27, 0xA1, 0, 0, 0, lbl_80387380, lbl_80387370);
                    } else if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13F) != 2) && (fn_8001DA20((u32) temp_r27, (u32) &arg_sp30) != NULL)) {
                        fn_8009145C(0xA1, (s32) &arg_sp30, 0, 0, lbl_80387380, lbl_80387370);
                    }
                }
                if (((u8) *(&arg_sp10 + var_r4_2) == 0) || !((f32) M2C_FIELD(var_r26, s16 *, 0x12) >= ((lbl_80387398 * (f32) lbl_80385AF4 * lbl_8038739C) + lbl_80387380))) {
                    temp_r3_5 = M2C_FIELD(var_r26, u32 **, 0);
                    if ((u32) *temp_r3_5 != (u32) M2C_FIELD(var_r26, u32 *, 8)) {
                        M2C_FIELD(var_r26, s32 *, 4) = 0;
                        M2C_FIELD(var_r26, u32 **, 0) = NULL;
                        M2C_FIELD(var_r26, s32 *, 0xC) = 0;
                        M2C_FIELD(var_r26, u32 *, 8) = 0U;
                        M2C_FIELD(var_r26, s16 *, 0x12) = (s16) (lbl_8038736C * -lbl_80385AF8);
                        M2C_FIELD(var_r26, s16 *, 0x16) = 0;
                        M2C_FIELD(var_r26, s16 *, 0x14) = 0;
                        M2C_FIELD(var_r26, u8 *, 0x10) = 6U;
                        M2C_FIELD(var_r26, u8 *, 0x11) = 6U;
                        M2C_FIELD(var_r26, s8 *, 0x1C) = 0;
                    } else {
                        /* add `extern f32 fn_80025BE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_r3_6 = fn_80025BE4((u32) temp_r3_5);
                        if (temp_r3_6 != NULL) {
                            var_r0_3 = temp_r3_6 + 0x40;
                        } else {
                            var_r0_3 = NULL;
                        }
                        var_r4_3 = var_r0_3;
                        if (var_r0_3 == NULL) {
                            var_r4_3 = lbl_802A2B50;
                        }
                        fn_8002045C((u32) &arg_sp20, (u32) var_r4_3);
                        if (!(arg_sp20 < lbl_80387370) && !(arg_sp20 >= lbl_803873D0) && !(arg_sp24 < lbl_80387370) && !(arg_sp24 >= lbl_803873EC) && !(arg_sp28 < lbl_80387370)) {
                            M2C_FIELD(var_r26, s16 *, 0x14) = (s16) arg_sp20;
                            M2C_FIELD(var_r26, s16 *, 0x16) = (s16) arg_sp24;
                            temp_r4 = M2C_FIELD(var_r26, u8 *, 0x10);
                            if (((u8) (&lbl_80385D04)[temp_r4] != 0) && ((temp_r0_3 = M2C_FIELD(var_r26, u8 *, 0x11), ((temp_r4 == temp_r0_3) != 0)) || (temp_r27 != (s32) temp_r0_3))) {
                                temp_r5_2 = (u8 *)&lbl_80387360 + (var_r4_2 * 2);
                                arg_sp20 += (f32) (s8) M2C_FIELD(temp_r5_2, u8 *, 0);
                                arg_sp24 += (f32) (s8) M2C_FIELD(temp_r5_2, u8 *, 1);
                            }
                            if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13F) == 2) && ((u8) M2C_FIELD(var_r26, u8 *, 0x10) == 0) && ((u8) M2C_FIELD(var_r26, u8 *, 0x11) == 0)) {
                                __m2c_bw1 = ((s32) arg_sp20);
                                fn_80036DFC((s32) &arg0->f_040, (s32) arg_sp20, (s32) arg_sp24, (s32) M2C_FIELD(var_r26, s16 *, 0x12), (s32) var_r4_2, (*( f32 *)(void *)&__m2c_bw1));
                            } else {
                                temp_r8_2 = M2C_FIELD(var_r26, s16 *, 0x12);
                                temp_f2_3 = lbl_80387398 * (f32) lbl_80385AF4;
                                var_f6 = lbl_80387380;
                                if ((f32) temp_r8_2 < (temp_f2_3 * lbl_8038739C)) {
                                    var_f6 = (lbl_80387394 * (f32) temp_r8_2) / temp_f2_3;
                                }
                                M2C_STRUCT_COPY((s32) &arg_sp5C + 4, (s32) (lbl_8020A378 - 4) + 4, 0x50);
                                if ((s32) var_r4_2 < 4) {
                                    temp_r3_7 = (u32) temp_r8_2 >> 0x1FU;
                                    temp_r0_4 = (temp_r8_2 << 0x1D) - temp_r3_7;
                                    temp_r0_5 = ((temp_r0_4 << 3) | (temp_r0_4 >> 0x1DU)) + temp_r3_7;
                                    if (temp_r0_5 < 4) {
                                        if (temp_r0_5 < 2) {
                                            goto block_91;
                                        }
                                        arg0->f_070 = lbl_80387380;
                                        arg0->f_074 = lbl_80387380;
                                        arg0->f_078 = lbl_80387380;
                                        arg0->f_07C = lbl_80387380;
                                    } else if ((temp_r0_5 >= 8) || (temp_r0_5 < 6)) {
block_91:
                                        temp_r3_8 = (unsigned char *)(&arg_sp60 + (var_r4_2 * 0x10));
                                        arg0->f_070 = M2C_FIELD(temp_r3_8, f32 *, 0);
                                        arg0->f_074 = M2C_FIELD(temp_r3_8, f32 *, 4);
                                        arg0->f_078 = M2C_FIELD(temp_r3_8, f32 *, 8);
                                        arg0->f_07C = M2C_FIELD(temp_r3_8, f32 *, 0xC);
                                    } else {
                                        arg0->f_070 = lbl_80387370;
                                        arg0->f_074 = lbl_80387370;
                                        arg0->f_078 = lbl_80387370;
                                        arg0->f_07C = lbl_80387380;
                                    }
                                } else {
                                    if (temp_r8_2 & 1) {
                                        var_f0_2 = lbl_803873A0;
                                    } else {
                                        var_f0_2 = lbl_803873A4;
                                    }
                                    arg0->f_074 = var_f0_2;
                                }
                                temp_f30_2 = (lbl_80387380 - var_f6) * lbl_803873B4;
                                var_r20 = 0;
                                arg0->f_07C = (var_f6 * lbl_803873AC) + lbl_803873A8;
                                arg0->f_068 = (s32) (lbl_803873B0 * var_f6);
                                temp_f2_4 = arg0->f_05C;
                                temp_f29_3 = -((temp_f2_4 * lbl_80385CEC) + temp_f30_2);
                                temp_f30_3 = (temp_f2_4 * lbl_80385CE8) + temp_f30_2;
                                do {
                                    arg0->f_040 = (temp_f30_3 * fn_8015F068(arg0->f_068)) + (f32) (s16) arg_sp20;
                                    arg0->f_044 = (temp_f29_3 * fn_8015EFD0(arg0->f_068)) + (f32) (s16) arg_sp24;
                                    fn_8016F89C(&arg0->f_040);
                                    var_r20 += 1;
                                    arg0->f_068 += 0x4000;
                                } while (var_r20 < 4);
                            }
                            *(&arg_sp10 + var_r4_2) = *(&arg_sp10 + var_r4_2) + 1;
                        }
                    }
                }
            }
            var_r28_2 += 1;
            var_r26 += 0x20;
        } while (var_r28_2 < 0x10);
    }
}
