#include "types.h"

typedef struct S_auto_fn_800514B8_text_0 {
    s32 f_000;
    u8 pad_004[0x30];
    s32 f_034;
    u8 pad_038[0x28];
    f32 f_060;
    f32 f_064;
    f32 f_068;
    s32 f_06C;
    s32 f_070;
    f32 f_074;
    s32 f_078;
    u8 pad_07C[0x24];
    u8 f_0A0;
    u8 pad_0A1[0x3];
    s32 f_0A4;
    s32 f_0A8;
    u8 pad_0AC[0x3A];
    u8 f_0E6;
    u8 pad_0E7[0x26];
    u8 f_10D;
    u8 pad_10E[0x2];
    f32 f_110;
    f32 f_114;
    f32 f_118;
    f32 f_11C;
    u8 pad_120[0x10];
    u8 f_130;
    u8 f_131;
    u8 f_132;
    u8 pad_133[0xF];
    u8 f_142;
    u8 pad_143[0x7];
    u16 f_14A;
    u8 pad_14C[0xA];
    u8 f_156;
    u8 f_157;
    u8 pad_158[0x20];
    s32 f_178;
    u8 pad_17C[0xE4];
    u8 f_260;
    u8 pad_261[0x1];
    u16 f_262;
    u8 pad_264[0x4];
    u16 f_268;
    u8 pad_26A[0x6];
    f32 f_270;
    f32 f_274;
    f32 f_278;
    f32 f_27C;
    u8 pad_280[0x30];
    u8 * f_2B0;
    u8 pad_2B4[0x34];
    f32 f_2E8;
    u8 f_2EC;
    u8 pad_2ED[0x13];
    s32 f_300;
    u8 pad_304[0x10];
    u8 f_314;
    u8 pad_315[0x6B];
    f32 f_380;
    s16 f_384;
    u8 pad_386[0x1A];
    s32 f_3A0;
} S_auto_fn_800514B8_text_0;
extern f32 fn_80066520();
extern s32 fn_8001D1FC();
extern s32 fn_80090D98();
extern s32 fn_80091020();
extern s32 fn_80091A44();
extern void fn_80016388();
extern void fn_80016560();
extern void fn_8001CE78();
extern void fn_8003DBF4();
extern void fn_80044E8C();
extern void fn_80046568();
extern void fn_800474F0();
extern void fn_80047DF4();
extern void fn_800481A4();
extern void fn_8004827C();
extern void fn_800482C4();
extern void fn_8004A61C();
extern void fn_80051ACC();
extern void fn_800520A0();
extern void fn_80052710();
extern void fn_80052A60();
extern void fn_8008C92C();
extern void fn_8008E61C();
extern void fn_800CB6B0();
extern void fn_80106FBC();
extern void fn_80107104();
extern const f32 lbl_80387918;
extern const f32 lbl_80387934;
extern const f32 lbl_80387938;
extern const f32 lbl_8038793C;
extern const f32 lbl_80387940;
extern const f32 lbl_80387944;
extern const f32 lbl_80387948;
extern const f32 lbl_8038794C;
extern const f32 lbl_80387950;
extern const f32 lbl_80387954;
extern const f32 lbl_80387958;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2B40[];

void fn_800514B8(S_auto_fn_800514B8_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u32 b0;
    u8 sp_frame[84] __attribute__((aligned(16)));
#define arg_sp0 (*(f32 *)(sp_frame - 0xBC))
#define arg_sp4 (*(f32 *)(sp_frame - 0xB8))
#define arg_sp8 (*(f32 *)(sp_frame - 0xB4))
#define arg_spC (*(f32 *)(sp_frame - 0xB0))
#define arg_sp10 (*(f32 *)(sp_frame - 0xAC))
#define arg_sp14 (*(f32 *)(sp_frame - 0xA8))
#define arg_sp18 (*(f32 *)(sp_frame - 0xA4))
#define arg_sp1C (*(f32 *)(sp_frame - 0xA0))
#define arg_sp20 (*(f32 *)(sp_frame - 0x9C))
#define arg_sp24 (*(f32 *)(sp_frame - 0x98))
#define arg_sp28 (*(f32 *)(sp_frame - 0x94))
#define arg_sp2C (*(f32 *)(sp_frame - 0x90))
#define arg_sp30 (*(f32 *)(sp_frame - 0x8C))
#define arg_sp34 (*(f32 *)(sp_frame - 0x88))
#define arg_sp38 (*(f32 *)(sp_frame - 0x84))
#define arg_sp3C (*(f32 *)(sp_frame - 0x80))
#define arg_sp40 (*(f32 *)(sp_frame - 0x7C))
#define arg_sp44 (*(f32 *)(sp_frame - 0x78))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f1;
    s16 temp_r3_5;
    s16 var_r0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5_2;
    s32 temp_r6;
    u8 temp_r5;
    u8 var_r4;

    if ((u8) arg0->f_0E6 < 4U) {
        fn_80016560(2, 0, -0x100);
        arg0->f_262 = 0;
        if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) == 0x1D) && ((s32) M2C_FIELD(lbl_802B2B40, s32 *, 0x6C) >= (s32) (arg0->f_3A0 - 3))) {
            arg0->f_260 = 1;
        }
        temp_f2 = arg0->f_274;
        if (temp_f2 > lbl_80387918) {
            arg0->f_274 = temp_f2 - lbl_80385B08;
        }
        temp_f2_2 = arg0->f_278;
        if (temp_f2_2 > lbl_80387918) {
            arg0->f_278 = temp_f2_2 - lbl_80385B08;
        }
        temp_f2_3 = arg0->f_27C;
        if (temp_f2_3 > lbl_80387918) {
            arg0->f_27C = temp_f2_3 - lbl_80385B08;
            if (arg0->f_27C <= lbl_80387918) {
                arg0->f_314 = 0;
            }
            arg0->f_10D |= 0x40;
        } else {
            arg0->f_10D &= ~0x40;
        }
        temp_f1 = arg0->f_270;
        if (temp_f1 > lbl_80387918) {
            arg0->f_270 = temp_f1 - lbl_80385B08;
        }
        arg0->f_2E8 += lbl_80385B08;
        if (arg0->f_2E8 > lbl_80387938) {
            arg0->f_2EC = 0;
        }
        if (M2C_FIELD(lbl_802A2B60, u16 *, 0x14A) & 4) {
            temp_r4 = arg0->f_300;
            if ((u8) M2C_FIELD(temp_r4, u8 *, 0x130) == 0) {
                M2C_FIELD(temp_r4, u8 *, 0x130) = 1U;
                M2C_FIELD(arg0->f_300, u8 *, 0x131) = (u8) arg0->f_156;
                temp_r5 = arg0->f_157;
                temp_r4_2 = arg0->f_300;
                M2C_FIELD(temp_r4_2, u8 *, 0x132) = temp_r5;
                arg0->f_156 = 0;
                arg0->f_157 = 0;
                fn_8004827C((s32) arg0, temp_r4_2, (s32) temp_r5);
            }
            goto block_65;
        }
        temp_r3 = arg0->f_300;
        if ((u8) M2C_FIELD(temp_r3, u8 *, 0x130) != 0) {
            M2C_FIELD(temp_r3, u8 *, 0x130) = 0U;
            arg0->f_156 = M2C_FIELD(arg0->f_300, u8 *, 0x131);
            arg0->f_157 = M2C_FIELD(arg0->f_300, u8 *, 0x132);
        }
        if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x142) == 5) {
            temp_r3_2 = arg0->f_300;
            if ((u8) M2C_FIELD(temp_r3_2, u8 *, 0xA0) != 0) {
                M2C_FIELD(temp_r3_2, u8 *, 0xA0) = 0U;
                temp_r3_3 = M2C_FIELD(arg0->f_300, s32 *, 0xA4);
                if ((temp_r3_3 >= 0) && (fn_80090D98(temp_r3_3) != 0)) {
                    M2C_FIELD(arg0->f_300, s32 *, 0xA4) = fn_80091020(M2C_FIELD(arg0->f_300, s32 *, 0xA4), lbl_80387918);
                }
                M2C_FIELD(arg0->f_300, s32 *, 0xA4) = fn_80091A44((s32) arg0->f_0E6, 0x10C, 0, 0, 0, lbl_80387934, lbl_80387918);
            }
        }
        if ((s32) M2C_FIELD(lbl_802B2B40, s32 *, 0x6C) < (s32) (arg0->f_3A0 - 1)) {
            fn_80106FBC((s32) lbl_802B2B40);
        }
        if (((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 3) && ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 4) && ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0x12) && ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) != 0x1F)) {
            var_f1 = lbl_8038793C;
            arg0->f_118 = M2C_FIELD(arg0->f_2B0, f32 *, 0x64);
            temp_f0 = arg0->f_118;
            if ((temp_f0 > var_f1) != 0) {

            } else {
                var_f1 = temp_f0;
            }
            arg0->f_114 = var_f1;
            var_f0 = lbl_80387940;
            temp_f1_2 = arg0->f_118;
            if (var_f0 > temp_f1_2) {

            } else {
                var_f0 = temp_f1_2;
            }
            arg0->f_11C = var_f0;
        }
        fn_800474F0((s32) arg0);
        if (((u8) arg0->f_156 != 0) && (temp_r0 = arg0->f_034, ((temp_r0 < 0) == 0)) && (temp_r0 <= 2)) {
            fn_800481A4(arg0, 1U);
        } else {
            fn_800481A4(arg0, 0U);
        }
        fn_8004A61C((u8 *) arg0);
        temp_r0_2 = arg0->f_034;
        if (temp_r0_2 != 2) {
            if (temp_r0_2 < 2) {
                if (temp_r0_2 != 0) {
                    if (temp_r0_2 < 0) {

                    } else {
                        fn_800520A0((s32) arg0);
                    }
                } else {
                    fn_80052A60((s32) arg0);
                }
            } else if (temp_r0_2 < 4) {
                fn_80051ACC((s32) arg0);
            }
        } else {
            fn_80052710((s32) arg0);
        }
        if ((u32) (arg0->f_000 + 0x10000) != 0xFFFF) {
            fn_80107104(arg0->f_110 * lbl_80385B00);
            var_r4 = 0;
            if (((s16) !arg0->f_384) && (arg0->f_380 > lbl_80387934)) {
                var_r4 = 1;
            }
            fn_800482C4(arg0, (u32) var_r4);
            fn_80047DF4((s32) arg0);
            temp_r0_3 = arg0->f_034;
            if ((temp_r0_3 >= 0) && (temp_r0_3 <= 2)) {
                fn_80044E8C((u32) arg0);
            }
            temp_r6 = arg0->f_300;
            fn_8008C92C((s32) &arg0->pad_07C[20], temp_r6 + 0x50, temp_r6 + 0x80, temp_r6 + 0x40, (s32) arg0, 6, 0);
            temp_r5_2 = arg0->f_300;
            fn_8008C92C((s32) &arg0->pad_07C[4], temp_r5_2 + 0x68, temp_r5_2 + 0x8C, (s32) &arg_sp30, (s32) arg0, 6, 1);
block_65:
            if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x142) <= 5U) {
                temp_r3_4 = arg0->f_3A0;
                if (((s32) M2C_FIELD(lbl_802B2B40, s32 *, 0x6C) >= (s32) (temp_r3_4 - 2)) && (fn_8001D1FC(temp_r3_4) == 0)) {
                    temp_r3_5 = (s16) arg0->f_268;
                    var_r0 = 1;
                    if (temp_r3_5 >= 1) {
                        var_r0 = temp_r3_5;
                    }
                    arg0->f_268 = (u16) var_r0;
                    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) == 2) {
                        fn_8003DBF4(M2C_FIELD(lbl_802A2B60, s32 *, 0x178), 0, 0xFF, 0, lbl_80387944);
                    }
                    if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
                        fn_8003DBF4(M2C_FIELD(lbl_802A2B60, s32 *, 0x178), 0, 0xFF, 0, lbl_80387948);
                        fn_8001CE78();
                    }
                }
            }
            fn_80046568((s32) arg0);
            if ((u8) arg0->f_156 != 0) {
                __m2c_bw1 = (arg0->f_070);
                arg_sp18 = (*( f32 *)(void *)&__m2c_bw1);
                arg_sp1C = arg0->f_074;
                __m2c_bw2 = (arg0->f_078);
                arg_sp20 = (*( f32 *)(void *)&__m2c_bw2);
                temp_f2_4 = arg0->f_110;
                temp_f31 = (temp_f2_4 / lbl_8038794C) * lbl_80387950;
                /* add `extern f32 fn_80066520(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_f1_3 = fn_80066520((s32) &arg_sp18, (s32) &arg_sp40, 0, 0x7FF, lbl_8038794C, temp_f2_4);
                arg_sp1C = temp_f1_3;
                temp_f6 = arg0->f_060;
                arg_sp18 += lbl_80387954 * temp_f6;
                temp_f5 = arg0->f_068;
                arg_sp20 += lbl_80387954 * temp_f5;
                temp_f4 = arg0->f_074;
                fn_800CB6B0((s32) &arg_sp10, arg0->f_300 + 0x138, (s32) arg0, (s32) &arg_sp18, (s32) (*( s16 *)(void *)&(arg_sp44)), ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1EU) & 1, 1, 0, temp_f31, lbl_80387954, temp_f4 - (f32) temp_f1_3, temp_f4, temp_f5, temp_f6);
            }
            if ((u8) arg0->f_156 != 0) {
                fn_8008E61C((u32) arg0->f_0A8, &arg0->pad_038[8]);
            }
        }
        fn_80016388(2, 0);
    }
}
