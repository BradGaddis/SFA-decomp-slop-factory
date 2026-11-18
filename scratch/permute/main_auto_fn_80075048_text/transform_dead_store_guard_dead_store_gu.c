#include "types.h"

extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern void fn_80014854();
extern void fn_80015A30();
extern void fn_80074E40();
extern void fn_8015D214();
extern void fn_80172958();
extern const f32 lbl_803880F0;
extern const f32 lbl_80388108;
extern const f32 lbl_8038810C;
extern const f32 lbl_80388110;
extern const f32 lbl_8038812C;
extern const f32 lbl_8038813C;
extern const f32 lbl_80388140;
extern const f32 lbl_80388144;
extern const f64 lbl_80388100;
extern const f64 lbl_80388118;
extern s32 lbl_80385190;
extern u8 lbl_8022BAD0[];
extern u8 lbl_802BD1D0[];

s32 fn_80075048(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    u8 sp_frame[8240] __attribute__((aligned(16)));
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
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_sp1E80 (*(s32 *)(sp_frame + 0x1E60))
#define arg_sp1E84 (*(s32 *)(sp_frame + 0x1E64))
#define arg_sp1EB0 (*(s32 *)(sp_frame + 0x1E90))
#define arg_sp1EB4 (*(s32 *)(sp_frame + 0x1E94))
#define arg_sp1EC8 (*(f32 *)(sp_frame + 0x1EA8))
#define arg_sp1ED0 (*(f64 *)(sp_frame + 0x1EB0))
#define arg_sp1ED8 (*(f64 *)(sp_frame + 0x1EB8))
#define arg_sp1EE0 (*(f64 *)(sp_frame + 0x1EC0))
#define arg_sp1EE8 (*(s32 *)(sp_frame + 0x1EC8))
#define arg_sp1EEC (*(s32 *)(sp_frame + 0x1ECC))
#define arg_sp1EF0 (*(s32 *)(sp_frame + 0x1ED0))
#define arg_sp1EF4 (*(s32 *)(sp_frame + 0x1ED4))
#define arg_sp1EF8 (*(u8* *)(sp_frame + 0x1ED8))
#define arg_sp1EFC (*(M2C_UNK* *)(sp_frame + 0x1EDC))
#define arg_sp1F00 (*(u8* *)(sp_frame + 0x1EE0))
#define arg_sp1F04 (*(u8* *)(sp_frame + 0x1EE4))
#define arg_sp1F08 (*(u8* *)(sp_frame + 0x1EE8))
#define arg_sp1F0C (*(u32 *)(sp_frame + 0x1EEC))
#define arg_sp1F10 (*(u32 *)(sp_frame + 0x1EF0))
#define arg_sp1F14 (*(u32 *)(sp_frame + 0x1EF4))
#define arg_sp1F18 (*(u32 *)(sp_frame + 0x1EF8))
#define arg_sp1F1C (*(s32 *)(sp_frame + 0x1EFC))

    M2C_UNK *var_r23;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f13;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f15_3;
    f32 temp_f16;
    f32 temp_f16_2;
    f32 temp_f16_3;
    f32 temp_f18;
    f32 temp_f19;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 temp_f4_6;
    f32 temp_f4_7;
    f32 temp_f4_8;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f32 var_f29;
    f32 var_f2;
    f32 var_f6;
    f32 var_f7;
    f64 var_f1;
    f64 var_f1_2;
    f64 var_f1_3;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r4_2;
    s16 temp_r6;
    s32 temp_r14;
    s32 temp_r15;
    s32 temp_r26;
    s32 temp_r3_3;
    s32 temp_r6_2;
    s32 var_r0;
    s32 var_r18;
    s32 var_r19;
    s32 var_r20;
    s32 var_r22;
    s32 var_r31;
    u8 *temp_r17;
    u8 *temp_r4;
    u8 *var_r16;
    u8 *var_r21;
    u8 *var_r24;
    u8 *var_r25;
    u8 *var_r15;

    arg_sp1F08 = lbl_802BD1D0;
    temp_r17 = lbl_802BD1D0 + 0x260;
    fn_80014854((s32) &arg_sp50, (s32) lbl_802BD1D0);
    fn_80015A30(&arg_sp10);
    fn_8015D214((s32) &arg_sp10);
    arg_sp1EF0 = 0;
    temp_r4 = arg_sp1F08 + 0x260;
    temp_f30 = farg0 * farg0;
    arg_sp1EE0 = (f64) lbl_80388108;
    arg_sp1ED0 = lbl_80388118;
    arg_sp1ED8 = (f64) lbl_8038810C;
    temp_f28 = lbl_80388144 * (f32) M2C_FIELD(temp_r4, s16 *, 0x432) * M2C_FIELD(temp_r4, f32 *, 4);
loop_49:
    temp_r3 = M2C_FIELD(temp_r17, s16 *, 0x430);
    if (arg_sp1EF0 < temp_r3) {
        var_r20 = 0;
        arg_sp1F0C = arg_sp1EF0 ^ 0x80000000;
        arg_sp1EC8 = (f32) (arg_sp1EF0 + 1) * temp_f28;
loop_47:
        if (var_r20 < (s16) M2C_FIELD(temp_r17, s16 *, 0x42E)) {
            temp_f4 = M2C_FIELD(temp_r17, f32 *, 4);
            temp_f2 = __fres(temp_f4);
            temp_r3_2 = M2C_FIELD(temp_r17, s16 *, 0x432);
            arg_sp1E80 = 0x43300000;
            temp_f5 = (f32) arg_sp1EE0 * temp_f2;
            arg_sp1E84 = temp_r3_2 ^ 0x80000000;
            temp_f15 = ((f32) arg_sp1ED8 * temp_f4) + arg_sp1EC8;
            temp_r14 = (s32) ((f32) temp_r3_2 * ((f32) var_r20 + temp_f5));
            temp_f16 = ((f32) arg_sp1ED8 + ((f32) arg_sp1F0C + temp_f5)) * temp_f4;
            temp_f14 = temp_f16 * fn_8015F068((u32) temp_r14);
            temp_f8 = (f32) arg_sp1EE0 - M2C_FIELD(lbl_80385190, f32 *, 0x54);
            temp_f9 = temp_f14 - M2C_FIELD(lbl_80385190, f32 *, 0x50);
            temp_f7 = (temp_f16 * fn_8015EFD0(temp_r14)) - M2C_FIELD(lbl_80385190, f32 *, 0x58);
            temp_f0 = (temp_f7 * temp_f7) + ((temp_f9 * temp_f9) + (temp_f8 * temp_f8));
            if (temp_f0 <= temp_f30) {
                temp_f6 = (temp_f7 * M2C_FIELD(lbl_80385190, f32 *, 0x4C)) + ((temp_f9 * M2C_FIELD(lbl_80385190, f32 *, 0x44)) + (temp_f8 * M2C_FIELD(lbl_80385190, f32 *, 0x48)));
                if (temp_f6 == temp_f15) {
                    temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                    temp_f4_2 = -temp_f6 * M2C_FIELD(lbl_80385190, f32 *, 0x94);
                    if (((f32) ((f64) temp_f3 * fabs((temp_f7 * M2C_FIELD(lbl_80385190, f32 *, 0x34)) + ((temp_f9 * M2C_FIELD(lbl_80385190, f32 *, 0x2C)) + (temp_f8 * M2C_FIELD(lbl_80385190, f32 *, 0x30))))) <= (temp_f15 + temp_f4_2)) && ((f32) ((f64) temp_f3 * fabs((temp_f7 * M2C_FIELD(lbl_80385190, f32 *, 0x40)) + ((temp_f9 * M2C_FIELD(lbl_80385190, f32 *, 0x38)) + (temp_f8 * M2C_FIELD(lbl_80385190, f32 *, 0x3C))))) <= ((M2C_FIELD(lbl_80385190, f32 *, 0x20) * temp_f4_2) + temp_f15))) {
                        var_f1 = arg_sp1EE0;
                        if (temp_f6 >= (f32) var_f1) {

                        } else {
                            if ((f32) var_f1 == temp_f0) {
                                var_f1_2 = lbl_80388100;
                            } else {
                                var_f1_2 = (f64) temp_f0 * __frsqrte(temp_f0);
                            }
                            var_f1 = (f64) (f32) (__fres(farg0) * var_f1_2);
                        }
                    } else {
                        var_f1 = (f64) lbl_803880F0;
                    }
                } else {
                    var_f1 = (f64) lbl_803880F0;
                }
            } else {
                var_f1 = (f64) lbl_803880F0;
            }
            if ((f32) var_f1 >= (f32) arg_sp1EE0) {
                temp_f18 = lbl_8038810C;
                temp_f19 = lbl_80388140;
                arg_sp1F00 = arg_sp1F08 + 0x6F0;
                temp_f20 = lbl_80388110;
                arg_sp1EFC = &arg_sp80;
                temp_f21 = lbl_8038812C;
                arg_sp1EF8 = arg_sp1F08 + 0x2664;
                temp_f22 = lbl_80388108;
                arg_sp1F10 = var_r20 ^ 0x80000000;
                arg_sp1F18 = (arg_sp1EF0 + 1) ^ 0x80000000;
                arg_sp1EE8 = 0;
                arg_sp1EEC = 0;
                arg_sp1EF4 = 1;
                arg_sp1F1C = 0x60;
                do {
                    var_r18 = 0;
                    var_r22 = 1;
                    var_r24 = arg_sp1F00;
                    var_r31 = 0xC;
                    var_r23 = arg_sp1EFC;
                    arg_sp1F04 = &temp_r17[arg_sp1F1C];
                    var_r21 = arg_sp1EF8;
                    arg_sp1F14 = arg_sp1EF4 ^ 0x80000000;
loop_18:
                    temp_f4_3 = M2C_FIELD(temp_r17, f32 *, 4);
                    temp_f2_2 = __fres(temp_f4_3);
                    temp_f23 = M2C_FIELD(var_r24, f32 *, 4);
                    temp_r15 = (s32) ((f32) M2C_FIELD(temp_r17, s16 *, 0x432) * ((M2C_FIELD(var_r24, f32 *, 0) * temp_f2_2) + (f32) arg_sp1F10));
                    temp_f15_2 = (temp_f18 + ((M2C_FIELD(var_r24, f32 *, 8) * temp_f2_2) + (f32) arg_sp1EF0)) * temp_f4_3;
                    temp_f16_2 = temp_f15_2 * fn_8015F068((u32) temp_r15);
                    temp_f5_2 = temp_f15_2 * fn_8015EFD0(temp_r15);
                    temp_f2_3 = temp_f16_2 - M2C_FIELD(lbl_80385190, f32 *, 0x50);
                    temp_f0_2 = M2C_FIELD(temp_r17, f32 *, 4);
                    temp_f1 = temp_f5_2 - M2C_FIELD(lbl_80385190, f32 *, 0x58);
                    var_f7 = M2C_FIELD(temp_r17, f32 *, 0x14);
                    var_f6 = M2C_FIELD(lbl_80385190, f32 *, 0x54);
                    temp_f4_4 = M2C_FIELD(temp_r17, f32 *, 0x484) * (temp_f0_2 * (((f32) arg_sp1F14 * temp_f19) + (f32) arg_sp1EF0));
                    temp_f4_5 = temp_f23 + (((M2C_FIELD(temp_r17, f32 *, 0x480) - var_f7) * __fres((temp_f4_4 * temp_f4_4) + temp_f20)) + var_f7);
                    temp_f3_2 = (temp_f18 * temp_f0_2) + (temp_f21 * (temp_f28 * ((temp_f21 * (f32) arg_sp1EEC * temp_f19) + (f32) arg_sp1F18)) * temp_f19);
                    temp_f13 = temp_f4_5 - var_f6;
                    temp_f0_3 = (temp_f1 * temp_f1) + ((temp_f2_3 * temp_f2_3) + (temp_f13 * temp_f13));
                    if (temp_f0_3 <= temp_f30) {
                        var_f7 = M2C_FIELD(lbl_80385190, f32 *, 0x4C);
                        temp_f8_2 = (temp_f1 * var_f7) + ((temp_f2_3 * M2C_FIELD(lbl_80385190, f32 *, 0x44)) + (temp_f13 * M2C_FIELD(lbl_80385190, f32 *, 0x48)));
                        if (lbl_80388108 == temp_f0_3) {
                            var_f1_3 = lbl_80388100;
                        } else {
                            var_f1_3 = (f64) temp_f0_3 * __frsqrte(temp_f0_3);
                        }
                        var_f6 = (f32) (__fres(farg0) * var_f1_3);
                        if (temp_f8_2 == temp_f3_2) {
                            temp_f2_4 = M2C_FIELD(lbl_80385190, f32 *, 0x98);
                            var_f7 = -temp_f8_2 * M2C_FIELD(lbl_80385190, f32 *, 0x94);
                            if (((f32) ((f64) temp_f2_4 * fabs((temp_f1 * M2C_FIELD(lbl_80385190, f32 *, 0x34)) + ((temp_f2_3 * M2C_FIELD(lbl_80385190, f32 *, 0x2C)) + (temp_f13 * M2C_FIELD(lbl_80385190, f32 *, 0x30))))) <= (temp_f3_2 + var_f7)) && ((f32) ((f64) temp_f2_4 * fabs((temp_f1 * M2C_FIELD(lbl_80385190, f32 *, 0x40)) + ((temp_f2_3 * M2C_FIELD(lbl_80385190, f32 *, 0x38)) + (temp_f13 * M2C_FIELD(lbl_80385190, f32 *, 0x3C))))) <= ((M2C_FIELD(lbl_80385190, f32 *, 0x20) * var_f7) + temp_f3_2))) {
                                if (temp_f8_2 >= lbl_80388108) {
                                    var_r0 = 1;
                                } else {
                                    var_r0 = 1;
                                }
                            } else {
                                var_r0 = 0;
                            }
                        } else {
                            var_r0 = 0;
                        }
                        var_f2 = lbl_80388108;
                        if (var_f6 < var_f2) {

                        } else {
                            var_f2 = lbl_8038813C * (lbl_80388110 - var_f6);
                            if (var_f2 > lbl_80388110) {
                                var_f2 = lbl_80388110;
                            }
                            if (var_f2 < lbl_80388108) {
                                var_f2 = lbl_80388108;
                            }
                        }
                        var_f29 = var_f2;
                    } else {
                        var_r0 = 0;
                        var_f29 = lbl_80388108;
                    }
                    if ((f32) var_r0 >= temp_f22) {
                        temp_r6 = M2C_FIELD(temp_r17, s16 *, 0x432);
                        temp_f2_5 = M2C_FIELD(var_r24, f32 *, 0);
                        arg_sp1EB4 = temp_r6 ^ 0x80000000;
                        arg_sp1EB0 = 0x43300000;
                        M2C_FIELD(var_r23, f32 *, 0) = temp_f16_2;
                        temp_f1_2 = (f32) temp_r6;
                        M2C_FIELD(var_r23, f32 *, 4) = temp_f4_5;
                        M2C_FIELD(var_r23, f32 *, 8) = temp_f5_2;
                        fn_80074E40((s32) var_r23, (s32) &M2C_FIELD(&arg_sp1F04[var_r31], M2C_UNK *, 0x118), (s32) (temp_f1_2 * ((temp_f2_5 * M2C_FIELD(temp_r17, f32 *, 8)) + (f32) var_r20)), M2C_FIELD(temp_r17, s32 *, 0x438), M2C_FIELD(temp_r17, s32 *, 0x43C), temp_f1_2, temp_f2_5, (f32) (*( f64 *)(void *)&(arg_sp1EB0)), temp_f4_5, temp_f5_2, var_f6, var_f7);
                        temp_f24 = lbl_8038810C;
                        var_r25 = lbl_8022BAD0 + 8;
                        temp_f25 = lbl_80388140;
                        var_r16 = var_r24 + 0x30;
                        temp_f26 = lbl_80388110;
                        var_r15 = (unsigned char *)(var_r23 + 0x30);
                        M2C_FIELD(var_r23, f32 *, 0x1C) = (f32) (M2C_FIELD(var_r23, f32 *, 0x1C) * var_f29);
                        var_r19 = 1;
                        do {
                            temp_f4_6 = M2C_FIELD(temp_r17, f32 *, 4);
                            temp_f2_6 = __fres(temp_f4_6);
                            temp_f15_3 = M2C_FIELD(var_r16, f32 *, 4);
                            temp_r26 = (s32) ((f32) M2C_FIELD(temp_r17, s16 *, 0x432) * ((M2C_FIELD(var_r16, f32 *, 0) * temp_f2_6) + (f32) var_r20));
                            temp_f14_2 = (temp_f24 + ((M2C_FIELD(var_r16, f32 *, 8) * temp_f2_6) + (f32) arg_sp1EF0)) * temp_f4_6;
                            temp_f16_3 = temp_f14_2 * fn_8015F068((u32) temp_r26);
                            temp_f1_3 = temp_f14_2 * fn_8015EFD0(temp_r26);
                            temp_r6_2 = arg_sp1EF4 + M2C_FIELD(var_r25, s32 *, 4);
                            temp_r4_2 = M2C_FIELD(temp_r17, s16 *, 0x432);
                            temp_f6_2 = M2C_FIELD(temp_r17, f32 *, 0x14);
                            temp_f7_2 = M2C_FIELD(temp_r17, f32 *, 0x484) * (M2C_FIELD(temp_r17, f32 *, 4) * (((f32) temp_r6_2 * temp_f25) + (f32) arg_sp1EF0));
                            arg_sp1E84 = temp_r4_2 ^ 0x80000000;
                            arg_sp1E80 = 0x43300000;
                            temp_f4_7 = __fres((temp_f7_2 * temp_f7_2) + temp_f26);
                            M2C_FIELD(var_r15, f32 *, 0) = temp_f16_3;
                            temp_f3_3 = (f32) temp_r4_2;
                            temp_f4_8 = ((M2C_FIELD(temp_r17, f32 *, 0x480) - temp_f6_2) * temp_f4_7) + temp_f6_2;
                            temp_f2_7 = temp_f15_3 + temp_f4_8;
                            M2C_FIELD(var_r15, f32 *, 4) = temp_f2_7;
                            if (M2C_FIELD(var_r15, f32 *, 4)) M2C_FIELD(var_r15, f32 *, 8) = temp_f1_3;
                            fn_80074E40((s32) var_r15, (s32) &M2C_FIELD(&temp_r17[((temp_r6_2 & 7) * 0x60) + (((var_r22 + M2C_FIELD(var_r25, s32 *, 0)) & 7) * 0xC)], M2C_UNK *, 0x118), (s32) (temp_f3_3 * ((M2C_FIELD(var_r16, f32 *, 0) * M2C_FIELD(temp_r17, f32 *, 8)) + (f32) var_r20)), M2C_FIELD(temp_r17, s32 *, 0x438), M2C_FIELD(temp_r17, s32 *, 0x43C), temp_f1_3, temp_f2_7, temp_f3_3, temp_f4_8, (f32) (*( f64 *)(void *)&(arg_sp1E80)), temp_f6_2, temp_f7_2);
                            var_r19 += 1;
                            var_r16 += 0x30;
                            var_r25 += 8;
                            M2C_FIELD(var_r15, f32 *, 0x1C) = (f32) (M2C_FIELD(var_r15, f32 *, 0x1C) * var_f29);
                            var_r15 += 0x30;
                        } while (var_r19 < 0xA);
                        M2C_FIELD(var_r21, s32 *, 0) = 0xA;
                        arg_sp1EFC += 0x1E0;
                        M2C_FIELD(var_r21, M2C_UNK **, 4) = var_r23;
                        var_r23 += 0x1E0;
                        var_r21 += 8;
                        arg_sp1EF8 += 8;
                        arg_sp1EE8 += 1;
                    }
                    var_r18 += 1;
                    var_r22 += 2;
                    var_r31 += 0x18;
                    var_r24 += 0x1E0;
                    if (var_r18 < 4) {
                        goto loop_18;
                    }
                    temp_r3_3 = arg_sp1EEC + 1;
                    arg_sp1EEC = temp_r3_3;
                    arg_sp1EF4 += 2;
                    arg_sp1F1C += 0xC0;
                    arg_sp1F00 += 0x780;
                } while (temp_r3_3 < 4);
                if (arg_sp1EE8 > 0) {
                    fn_80172958((u32) (arg_sp1F08 + 0x2664), (u32) arg_sp1EE8, M2C_FIELD(temp_r17, u32 *, 0x434), 0x01019854U);
                }
            }
            var_r20 += 1;
            goto loop_47;
        }
        arg_sp1EF0 += 1;
        goto loop_49;
    }
    return (s32) temp_r3;
}
