#include "types.h"

typedef struct S_fn_11_26A44_0 {
    u8 pad_000[0x6];
    u16 f_006;
    u8 pad_008[0x8];
    s32 f_010;
    u8 pad_014[0x6C];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x4];
    u8 * f_090;
    u8 * f_094;
    u8 * f_098;
    u8 pad_09C[0x24];
    s32 f_0C0;
    u8 pad_0C4[0xC];
    f32 f_0D0;
    f32 f_0D4;
    f32 f_0D8;
    u8 pad_0DC[0x2];
    s16 f_0DE;
    u8 pad_0E0[0x14];
    s16 f_0F4;
    u8 pad_0F6[0xA];
    s32 f_100;
    u8 pad_104[0x24];
    s32 f_128;
    s16 f_12C;
    u16 f_12E;
    u8 pad_130[0x28];
    u16 f_158;
    u8 pad_15A[0x46];
    f32 f_1A0;
    f32 f_1A4;
    f32 f_1A8;
    u8 pad_1AC[0x4];
    u8 * f_1B0;
    u8 * f_1B4;
    u8 * f_1B8;
    f32 f_1BC;
    s32 f_1C0;
    s32 f_1C4;
    u8 pad_1C8[0x4];
    f32 f_1CC;
    u8 pad_1D0[0xC];
    f32 f_1DC;
    f32 f_1E0;
    f32 f_1E4;
    s32 f_1E8;
    u8 pad_1EC[0x28];
    u8 * f_214;
} S_fn_11_26A44_0;
extern f32 fn_11_418AC();
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern s32 fn_11_3607C();
extern s32 fn_11_3BD3C();
extern s32 fn_11_3D610();
extern s32 fn_11_41D64();
extern void fn_11_38D38();
extern void fn_11_3B74C();
extern void fn_11_41E04();
extern void fn_11_420F8();
extern void fn_8001FDE0();
extern void fn_80067728();
extern void fn_8008DFAC();
extern void fn_800FE83C();
extern void fn_8010A61C();
extern void fn_801272A4();
extern void fn_8015E874();
extern void fn_8015E8DC();
extern const f32 lbl_11_rodata_11AC;
extern const f32 lbl_11_rodata_11B0;
extern const f32 lbl_11_rodata_11B4;
extern const f32 lbl_11_rodata_11BC;
extern const f32 lbl_11_rodata_11D4;
extern const f32 lbl_11_rodata_11F0;
extern const f32 lbl_11_rodata_1204;
extern const f32 lbl_11_rodata_1208;
extern const f32 lbl_11_rodata_120C;
extern const f64 lbl_11_rodata_1210;
extern u8 lbl_11_rodata_1190[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];

s32 fn_11_26A44(S_fn_11_26A44_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    u8 sp_frame[176] __attribute__((aligned(16)));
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
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(u8 *)(sp_frame + 0x50))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_sp88 (*(M2C_UNK *)(sp_frame + 0x68))
#define arg_sp8C (*(f32 *)(sp_frame + 0x6C))
#define arg_sp94 (*(M2C_UNK *)(sp_frame + 0x74))
#define arg_spB4 (*(M2C_UNK *)(sp_frame + 0x94))
#define arg_spBC (*(M2C_UNK *)(sp_frame + 0x9C))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f5;
    f32 var_f0;
    s32 temp_cr0_eq;
    s32 temp_r30;
    s32 temp_ret;
    u16 temp_r0;
    u16 temp_r3;
    u8 *temp_r3_2;
    u8 *var_r3;

    temp_r30 = fn_11_3D610(arg0->f_128);
    if ((s16) arg0->f_0DE > 0) {
        fn_800FE83C(0, temp_r30, arg0->f_080, arg0->f_084, arg0->f_088);
    }
    if ((temp_r30 == 1) || (temp_r30 == 3)) {
        fn_11_41E04(&arg_sp70, (u8 *) arg0->f_0C0, &arg0->pad_014[0x2C]);
        fn_8010A61C((u32) &arg_sp70, (u32) arg0);
    }
    fn_8001FDE0(arg0);
    if (arg0->f_12E & 0x2000) {
        arg0->f_1CC -= lbl_11_rodata_11F0;
        if (arg0->f_1CC <= lbl_11_rodata_11B0) {
            arg0->f_1CC = lbl_11_rodata_11B0;
            arg0->f_12E &= 0xFFFFDFFF;
        }
    }
    temp_r0 = arg0->f_158;
    if ((temp_r0 != 0) && (temp_r0 == 0x53)) {
        arg_sp60 = fn_8015F068((u32) arg0->f_094);
        arg_sp68 = fn_8015EFD0((s32) arg0->f_094);
        fn_8015E8DC(&arg_sp60, &arg_sp60, lbl_11_rodata_11D4);
        arg_sp64 = lbl_11_rodata_11B4;
        fn_8015E874(&arg0->pad_130[4], &arg0->f_080, &arg_sp60);
        temp_f2 = arg0->f_1E4;
        if (temp_f2 > lbl_11_rodata_11B0) {
            arg0->f_1E4 = temp_f2 - *lbl_80385B08;
            if (arg0->f_1E4 < lbl_11_rodata_11B0) {
                arg0->f_1E4 = lbl_11_rodata_11B0;
            }
        } else if (fn_80025494((u32) arg0->pad_130, lbl_11_rodata_11B0) > 0) {
            arg0->f_1E4 = lbl_11_rodata_11B4;
        }
    }
    temp_r3 = arg0->f_12E;
    if ((temp_r3 & 0x40) && (temp_r3 & 0x1000)) {
        fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x33U, (u32) arg0->pad_1D0, 0U, 0U, 1U, lbl_11_rodata_1204);
        arg0->f_12E &= 0xFFFFEFFF;
    }
    if (!(arg0->f_12E & 4)) {
        arg0->f_1A4 -= lbl_11_rodata_1208 * *lbl_80385B08 * *lbl_80385B08;
        arg0->f_084 += arg0->f_1A4;
        arg0->f_080 += arg0->f_1A0;
        arg0->f_088 += arg0->f_1A8;
    }
    fn_11_420F8(&arg0->f_0D0, lbl_11_rodata_11AC);
    arg0->f_080 += arg0->f_0D0;
    arg0->f_084 += arg0->f_0D4;
    temp_f2_2 = arg0->f_088;
    temp_f1 = temp_f2_2 + arg0->f_0D8;
    arg0->f_088 = temp_f1;
    arg0->f_0D0 = lbl_11_rodata_11B0;
    arg0->f_0D4 = lbl_11_rodata_11B0;
    arg0->f_0D8 = lbl_11_rodata_11B0;
    fn_80024194((u32) arg0, (u32) &arg_sp50, temp_f1, temp_f2_2);
    fn_11_420F8(&arg_sp50, lbl_11_rodata_11AC);
    arg0->f_080 += arg_sp50;
    arg0->f_084 += arg_sp54;
    arg0->f_088 += arg_sp58;
    temp_f1_2 = arg0->f_080;
    arg_sp40 = temp_f1_2;
    temp_f5 = arg0->f_084;
    arg_sp44 = temp_f5;
    temp_f2_3 = arg0->f_088;
    arg_sp48 = temp_f2_3;
    arg_sp44 = temp_f5 + (lbl_11_rodata_11AC + arg0->f_1E0);
    fn_80067828(temp_f1_2, temp_f2_3, lbl_11_rodata_11BC);
    __m2c_bw1 = (fn_80065284((u32) &arg_sp40, (u32) &arg_spB4, 0U, 0x20U, arg0->f_1E0));
    temp_f1_3 = (*( f32 *)(void *)&__m2c_bw1);
    temp_cr0_eq = temp_f1_3 == lbl_11_rodata_11B0;
    arg0->f_12E &= 0xFFFFFF7F;
    if (temp_cr0_eq != 0) {
        fn_8015E8DC(&arg_sp40, &arg_spBC, temp_f1_3);
        arg0->f_080 += arg_sp40;
        arg0->f_084 += arg_sp44;
        arg0->f_088 += arg_sp48;
        arg0->f_12E |= 0x80;
    }
    arg0->f_12E &= 0xFFFFFBFF;
    arg_sp20 = M2C_FIELD(lbl_11_rodata_1190, f32 *, 0);
    arg_sp24 = M2C_FIELD(lbl_11_rodata_1190, f32 *, 4);
    arg_sp28 = M2C_FIELD(lbl_11_rodata_1190, f32 *, 8);
    __m2c_bw2 = (M2C_FIELD(lbl_11_rodata_1190, f32 *, 4));
    __m2c_bw3 = (M2C_FIELD(lbl_11_rodata_1190, f32 *, 0));
    temp_ret = fn_11_41D64((s32) &arg0->f_080, (s32) &arg_sp20, (s32) &arg0->pad_014[0x2C], (*( s32 *)(void *)&__m2c_bw2), (*( s32 *)(void *)&__m2c_bw3), (s32) lbl_11_rodata_1190);
    temp_f1_4 = (*( f32 *)(void *)&(temp_ret));
    if (temp_ret == 0) {
        arg0->f_12E |= 0x400;
    }
    if ((u32) arg0->f_1E8 != 0U) {
        temp_r3_2 = arg0->f_214;
        if (temp_r3_2 != NULL) {
            fn_800940CC((u32) (temp_r3_2 + 0x38), (u32) arg0->pad_1EC, temp_f1_4);
        } else {
            fn_800940CC((u32) (arg0 + 0x21C), (u32) arg0->pad_1EC, temp_f1_4);
        }
        fn_80094654(lbl_11_rodata_11B4);
    }
    arg_sp2C = arg0->f_080;
    temp_f1_5 = arg0->f_084;
    arg_sp30 = temp_f1_5;
    temp_f1_6 = arg0->f_088;
    arg_sp34 = temp_f1_6;
    arg_sp30 = temp_f1_5 + lbl_11_rodata_11B4;
    __m2c_bw4 = (fn_80066520((u32) &arg_sp2C, (u32) &arg_sp80, 0U, 0x20U, temp_f1_6));
    temp_f31 = (*( f32 *)(void *)&__m2c_bw4);
    arg0->f_1DC = arg_sp8C;
    fn_80067728();
    arg_sp18 = (s16) arg0->f_090;
    (*( s16 *)(void *)&(arg_sp18)) = (s16) arg0->f_094;
    arg_sp1C = (s16) arg0->f_098;
    fn_8008DFAC((s32) arg0->f_12C, (s32) &arg_sp94, (s32) &arg_sp88, (s32) &arg_sp18, 0);
    arg0->f_12E &= 0xFFFFF7FF;
    temp_f31_2 = arg0->f_084 - temp_f31;
    if ((s16) arg0->f_0DE > 0) {
        var_f0 = lbl_11_rodata_120C;
    } else {
        var_f0 = lbl_11_rodata_11B0;
    }
    if (temp_f31_2 < var_f0) {
        arg0->f_12E |= 0x800;
        arg0->f_084 -= temp_f31_2 - var_f0;
        arg0->f_1A4 = lbl_11_rodata_11B0;
    }
    fn_801272A4();
    if ((u32) (arg0->f_100 & 7) == (u32) (M2C_ERROR(/* Read from unset register $r3 */) & 7)) {
        fn_11_38D38((u32) arg0->f_128, 3);
        arg0->f_1BC = fn_11_418AC((u8 *) &arg0->f_080, (u8 *) &arg0->f_090, (u32) arg0->f_1C0, arg0->f_1C4);
    }
    if ((s16) arg0->f_0DE <= 0) {
        arg0->f_090 = &arg0->f_090[arg0->f_1B0];
        arg0->f_094 = &arg0->f_094[arg0->f_1B4];
        var_r3 = arg0->f_098;
        arg0->f_098 = &var_r3[arg0->f_1B8];
        if ((temp_f31_2 == lbl_11_rodata_11B0) || (arg0->f_12E & 0x80)) {
            var_r3 = (u8 *) arg0->f_12E;
            if (!((s32) var_r3 & 4)) {
                arg0->f_12E = (s32) var_r3 | 4;
                var_r3 = fn_11_3607C(arg0->f_010, (s32) arg0->f_0F4, (s32) &arg0->f_080, (s32) &arg0->f_090, 0);
                arg0->f_006 &= 0xFFFE;
            }
        }
        if (arg0->f_12E & 4) {
            arg0->f_1A8 = lbl_11_rodata_11B0;
            arg0->f_1A0 = lbl_11_rodata_11B0;
            arg0->f_1B8 = NULL;
            arg0->f_1B4 = NULL;
            arg0->f_1B0 = NULL;
            fn_11_3B74C(arg0, (u8 *) arg0->f_128);
            fn_8003CE84((u32) lbl_802B2900, (u32) arg0);
            return fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
        }
        /* Duplicate return node #47. Try simplifying control flow for better match */
        return (s32) var_r3;
    }
    if (fn_11_3BD3C((s32) arg0) < 0) {
        fn_11_3B74C(arg0, (u8 *) arg0->f_128);
        fn_8003CE84((u32) lbl_802B2900, (u32) arg0);
        return fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
    }
    var_r3 = (u8 *) &lbl_11_rodata_1210;
    if (arg0->f_084 < *(u8 *) &lbl_11_rodata_1210) {
        fn_11_3B74C(arg0, (u8 *) arg0->f_128);
        fn_8003CE84((u32) lbl_802B2900, (u32) arg0);
        var_r3 = fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
    }
    return (s32) var_r3;
}
