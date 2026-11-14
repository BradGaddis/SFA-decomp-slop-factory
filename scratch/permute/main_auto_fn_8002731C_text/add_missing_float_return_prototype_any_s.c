#include "types.h"

typedef struct S_auto_fn_8002731C_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    u8 pad_00C[0x10];
    f32 f_01C;
    f32 f_020;
    u8 pad_024[0x4];
    f32 f_028;
    s32 f_02C;
    f32 f_030;
    f32 f_034;
    f32 f_038;
    f32 f_03C;
    u8 pad_040[0xE];
    u8 f_04E;
    u8 pad_04F[0x1];
    s32 f_050;
    u8 pad_054[0x4];
    f32 f_058;
    f32 f_05C;
    f32 f_060;
    u8 pad_064[0xC];
    u8 f_070;
    u8 pad_071[0x3];
    s32 f_074;
    u8 pad_078[0x8];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x34];
    s32 f_0C0;
    f32 f_0C4;
    f32 f_0C8;
    f32 f_0CC;
    f32 f_0D0;
    u16 f_0D4;
    u8 pad_0D6[0x66];
    u8 f_13C;
} S_auto_fn_8002731C_text_0;
typedef struct S_auto_fn_8002731C_text_1 {
    u8 pad_000[0x6];
    u16 f_006;
    u8 pad_008[0x18];
    s32 f_020;
    u8 pad_024[0x8];
    s32 f_02C;
    u8 pad_030[0x50];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x34];
    s32 f_0C0;
    f32 f_0C4;
    f32 f_0C8;
    f32 f_0CC;
    f32 f_0D0;
    u16 f_0D4;
    u8 pad_0D6[0xB6];
    s32 f_18C;
} S_auto_fn_8002731C_text_1;
extern f32 fn_80076534();
extern s32 fn_80025774();
extern s32 fn_8003D1D4();
extern s32 memset();
extern void * fn_8001F194();
extern void fn_80025264();
extern void fn_80025960();
extern void fn_80061F84();
extern void fn_8009145C();
extern void fn_800CDEF4();
extern void fn_800D335C();
extern void fn_8015E874();
extern void fn_8015E8DC();
extern const f32 lbl_803870B8;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870D8;
extern const f32 lbl_803870E4;
extern const f32 lbl_803870F0;
extern const f64 lbl_803870C0;
extern f32 lbl_80385B08;
extern u8 lbl_802A2B60[];
extern u8 lbl_802A3050[];
extern u8 lbl_802B2900[];
extern void fn_800264B8();

s32 fn_8002731C(S_auto_fn_8002731C_text_0 *arg0, S_auto_fn_8002731C_text_1 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    u8 sp_frame[272] __attribute__((aligned(16)));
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
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp60 (*(u8 *)(sp_frame + 0x40))
#define arg_sp64 (*(s32 *)(sp_frame + 0x44))
#define arg_sp68 (*(u16 *)(sp_frame + 0x48))
#define arg_sp6C (*(s32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp8C (*(u8 *)(sp_frame + 0x6C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(u16 *)(sp_frame + 0x74))
#define arg_sp98 (*(s16 *)(sp_frame + 0x78))
#define arg_sp9C (*(s16 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spAC (*(f32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(s32 *)(sp_frame + 0x98))
#define arg_spBC (*(s32 *)(sp_frame + 0x9C))
#define arg_spC0 (*(s32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(u32 *)(sp_frame + 0xA8))
#define arg_spCC (*(s16 *)(sp_frame + 0xAC))
#define arg_spD0 (*(s16 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spDC (*(f32 *)(sp_frame + 0xBC))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spEC (*(s32 *)(sp_frame + 0xCC))
#define arg_spF0 (*(s32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(s32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xD8))
#define arg_spFC (*(u32 *)(sp_frame + 0xDC))
#define arg_sp100 (*(u32 *)(sp_frame + 0xE0))
#define arg_sp104 (*(f32 *)(sp_frame + 0xE4))
#define arg_sp108 (*(f32 *)(sp_frame + 0xE8))
#define arg_sp10C (*(f32 *)(sp_frame + 0xEC))
#define arg_sp110 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp11C (*(f32 *)(sp_frame + 0xFC))
#define arg_sp120 (*(u8 *)(sp_frame + 0x100))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;
    s16 var_r29;
    s32 temp_r24;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 var_r30;
    s32 var_r31;
    u32 var_r25;
    u8 *temp_r24_2;
    u8 *temp_r26;
    u8 temp_r25;
    u8 temp_r31;
    u8 temp_r31_2;
    u8 *temp_r3_2;
    u8 *temp_r3_4;

    var_r31 = 0;
    var_r29 = 0;
    var_f31 = arg0->f_01C * lbl_80385B08;
    fn_8015E8DC(&arg_sp30, &arg0->pad_00C[4], var_f31);
    fn_8015E874(&arg_sp30, &arg_sp30, arg0);
    if (var_f31 <= lbl_803870F0) {
        arg0->f_000 = arg_sp30;
        arg0->f_004 = arg_sp34;
        arg0->f_008 = arg_sp38;
        temp_f1 = arg0->f_020 - lbl_80385B08;
        arg0->f_020 = temp_f1;
        if (temp_f1 == lbl_803870B8) {
            var_r31 = 1;
        }
        return var_r31;
    }
    var_r30 = 0;
    fn_80061F84((s32) arg0, (s32) &arg0->pad_00C[4], (s32) &arg_spCC, 0, 0x10, lbl_803870E4, var_f31);
    var_f29 = M2C_ERROR(/* Read from unset register $f1 */);
    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) == 0x1E) {
        var_f30 = lbl_803870B8;
        if (var_f29 >= var_f30) {
            var_f30 = var_f29;
        }
        temp_f1_2 = fn_80076534((s32) arg0, (s32) &arg0->pad_00C[4], (s32) &arg_sp98);
        if (temp_f1_2 >= lbl_803870B8) {
            var_f29 = temp_f1_2 + var_f30;
            arg_spCC = arg_sp98;
            arg_spCC = arg_sp98;
            arg_spD0 = arg_sp9C;
            arg_spD0 = arg_sp9C;
            arg_spD4 = arg_spA0;
            arg_spD8 = arg_spA4;
            arg_spDC = arg_spA8;
            arg_spE0 = arg_spAC;
            arg_spE4 = arg_spB0;
            arg_spE8 = arg_spB4;
            arg_spEC = arg_spB8;
            arg_spF0 = arg_spBC;
            arg_spF4 = arg_spC0;
            arg_spF8 = arg_spC4;
            arg_spFC = arg_spC8;
        }
    }
    if (var_f29 >= lbl_803870B8) {
        var_r30 = 1;
        if (arg_spFC != 0U) {
            var_r30 = 2;
            arg_sp100 = arg_spFC;
            arg_sp108 = arg_spE0;
            arg_sp10C = arg_spE4;
            arg_sp110 = arg_spE8;
            arg_sp114 = arg_spD4;
            arg_sp118 = arg_spD8;
            arg_sp11C = arg_spDC;
            arg_sp104 = (var_f31 - arg_spF8) / var_f31;
            arg_sp120 = (s8) arg_spD0;
        }
        var_f31 -= var_f29;
        var_r29 = arg_spD0;
        fn_8015E8DC(&arg_sp20, &arg0->pad_00C[4], var_f31 - lbl_803870E4);
        fn_8015E874(&arg_sp20, &arg_sp20, arg0);
    }
    arg0->f_028 = arg0->f_000;
    arg0->f_02C = arg0->f_004;
    arg0->f_030 = arg0->f_008;
    fn_8015E8DC(&arg0->f_034, &arg0->pad_00C[4], var_f31);
    arg0->f_034 += arg0->f_000;
    arg0->f_038 += arg0->f_004;
    arg0->f_03C += arg0->f_008;
    if (fn_80025774((u32) arg0->pad_024, (u32) &arg0->f_050) != 0) {
        temp_r30 = arg0->f_074;
        temp_r28 = temp_r30 * 0x28;
        temp_r26 = lbl_802A3050 + 6;
        temp_r0 = *(temp_r26 + temp_r28);
        if (temp_r0 > 0) {
            temp_r31 = arg0->f_04E;
            temp_r25 = arg0->f_070;
            temp_r24 = arg0->f_050;
            if ((temp_r30 >= 0) && (temp_r30 < 0xA8)) {
                if ((temp_r30 == 0x17) || (temp_r30 == 0x20)) {
                    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r3 = fn_8003D1D4((u32) lbl_802B2900, M2C_FIELD(lbl_802A2B60, u32 *, 0x18C), -1, 0x400);
                    if (temp_r3 != 0) {
                        temp_r3_2 = fn_8001F194((s32) (u16) temp_r30);
                        M2C_FIELD(temp_r3, void (**)(), 0x20) = fn_800264B8;
                        M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
                        M2C_FIELD(temp_r3, s32 *, 0xC0) = temp_r30;
                        M2C_FIELD(temp_r3, s16 *, 0xD4) = (s16) temp_r31;
                        M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803870B8;
                        M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_803870D8;
                        M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_803870B8;
                        M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_2, s16 *, 6);
                        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) arg0->f_058;
                        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) arg0->f_05C;
                        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) arg0->f_060;
                        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
                        fn_800D335C((s32) &arg_sp18, temp_r3 + 0xD8, 0, 0x2A2, (s32) &arg0->f_058, 0, 0, 1, lbl_803870C8, (f32) lbl_803870C0, lbl_803870B8);
                    }
                    fn_8009145C(0x85, (s32) &arg0->f_058, 0, 0, lbl_803870C8, lbl_803870B8);
                } else if (temp_r0 >= 0) {
                    fn_8009145C(0x82, (s32) &arg0->f_058, 0, 0, lbl_803870C8, lbl_803870B8);
                    fn_800CDEF4(0, temp_r30, (s32) temp_r25, (s32) &arg0->f_058, 0, 1, lbl_803870C8);
                    memset((s32) &arg_sp6C, 0, 0x2C);
                    arg_sp90 = 0xF70;
                    temp_r4 = *(temp_r26 + temp_r28);
                    arg_sp6C = temp_r24;
                    arg_sp8C = 1;
                    arg_sp70 = arg0->f_058;
                    temp_f2 = arg0->f_05C;
                    arg_sp74 = temp_f2;
                    temp_f1_3 = arg0->f_060;
                    arg_sp78 = temp_f1_3;
                    arg_sp7C = (f32) temp_r4;
                    arg_sp94 = (s16) temp_r30;
                    arg_sp94 = temp_r31;
                    fn_80025264((s32) &arg_sp6C, temp_r4 ^ 0x80000000, 1, temp_f1_3, temp_f2);
                }
            }
        } else {
            fn_800CDEF4(arg0->f_050, temp_r30, (s32) arg0->f_070, (s32) &arg0->f_058, (s32) arg0->pad_064, 1, lbl_803870C8);
        }
        var_r31 = 2;
        arg0->f_000 = arg0->f_058;
        arg0->f_004 = arg0->f_05C;
        arg0->f_008 = arg0->f_060;
    } else {
        arg0->f_000 = arg0->f_034;
        arg0->f_004 = arg0->f_038;
        arg0->f_008 = arg0->f_03C;
        if ((var_r30 != 0) || (arg1 != NULL)) {
            var_r25 = 0U;
            if (var_r30 >= 2) {
                fn_80025960((s32) arg0->pad_024, (s32) &arg_sp100);
                var_r25 = arg_sp100;
            }
            temp_r30_2 = arg0->f_074;
            temp_r28_2 = temp_r30_2 * 0x28;
            temp_r24_2 = lbl_802A3050 + 6;
            temp_r0_2 = *(temp_r24_2 + temp_r28_2);
            if (temp_r0_2 > 0) {
                temp_r31_2 = arg0->f_04E;
                if ((temp_r30_2 >= 0) && (temp_r30_2 < 0xA8)) {
                    if ((temp_r30_2 == 0x17) || (temp_r30_2 == 0x20)) {
                        temp_r3_3 = fn_8003D1D4((u32) lbl_802B2900, M2C_FIELD(lbl_802A2B60, u32 *, 0x18C), -1, 0x400);
                        if (temp_r3_3 != 0) {
                            temp_r3_4 = fn_8001F194((s32) (u16) temp_r30_2);
                            M2C_FIELD(temp_r3_3, void (**)(), 0x20) = fn_800264B8;
                            M2C_FIELD(temp_r3_3, s32 *, 0x2C) = 0;
                            M2C_FIELD(temp_r3_3, s32 *, 0xC0) = temp_r30_2;
                            M2C_FIELD(temp_r3_3, s16 *, 0xD4) = (s16) temp_r31_2;
                            M2C_FIELD(temp_r3_3, f32 *, 0xC4) = (f32) lbl_803870B8;
                            M2C_FIELD(temp_r3_3, f32 *, 0xC8) = (f32) lbl_803870D8;
                            M2C_FIELD(temp_r3_3, f32 *, 0xCC) = (f32) lbl_803870B8;
                            M2C_FIELD(temp_r3_3, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_4, s16 *, 6);
                            M2C_FIELD(temp_r3_3, f32 *, 0x80) = arg_sp20;
                            M2C_FIELD(temp_r3_3, f32 *, 0x84) = arg_sp24;
                            M2C_FIELD(temp_r3_3, f32 *, 0x88) = arg_sp28;
                            M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) | 1);
                            fn_800D335C((s32) &arg_sp10, temp_r3_3 + 0xD8, 0, 0x2A2, (s32) &arg_sp20, 0, 0, 1, lbl_803870C8, (f32) lbl_803870C0, lbl_803870B8);
                        }
                        fn_8009145C(0x85, (s32) &arg_sp20, 0, 0, lbl_803870C8, lbl_803870B8);
                    } else if (temp_r0_2 >= 0) {
                        fn_8009145C(0x82, (s32) &arg_sp20, 0, 0, lbl_803870C8, lbl_803870B8);
                        fn_800CDEF4(0, temp_r30_2, (s32) (u16) var_r29, (s32) &arg_sp20, 0, 1, lbl_803870C8);
                        memset((s32) &arg_sp40, 0, 0x2C);
                        arg_sp40 = (*( f32 *)(void *)&(var_r25));
                        arg_sp64 = 0xF70;
                        arg_sp60 = 1;
                        arg_sp44 = arg_sp20;
                        arg_sp48 = arg_sp24;
                        arg_sp4C = arg_sp28;
                        arg_sp50 = (f32) *(temp_r24_2 + temp_r28_2);
                        arg_sp68 = (s16) temp_r30_2;
                        arg_sp68 = temp_r31_2;
                        fn_80025264((s32) &arg_sp40, 1, 0xF70, (f32) lbl_803870C0, arg_sp28, arg_sp24, arg_sp20);
                    }
                }
            } else {
                fn_800CDEF4(0, temp_r30_2, (s32) (u16) var_r29, (s32) &arg_sp20, 0, 1, lbl_803870C8);
            }
            var_r31 = 3;
        } else {
            temp_f1_4 = arg0->f_020 - lbl_80385B08;
            arg0->f_020 = temp_f1_4;
            if (temp_f1_4 == lbl_803870B8) {
                var_r31 = 1;
            }
        }
    }
    return var_r31;
}
