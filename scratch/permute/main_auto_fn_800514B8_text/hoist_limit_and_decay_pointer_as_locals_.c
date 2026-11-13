#include "types.h"

extern f32 fn_8004A61C();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2B40;
extern f32 lbl_80385B08;
extern const f32 lbl_80387918;
extern const f32 lbl_80387934;
extern const f32 lbl_80387938;
extern f32 lbl_8038793C;
extern f32 lbl_80387940;
extern const f32 lbl_80387944;
extern const f32 lbl_80387948;
extern const f32 lbl_8038794C;
extern const f32 lbl_80387950;
extern f32 lbl_80387954;

void fn_800514B8(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[68] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp44 (*(s16 *)(sp_frame + 0x24))

    f32 temp_f0;
    s16 var_r0;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    s16 temp_r3_5;
    f32 temp_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r3_3;
    s32 temp_r3_4;
    u8 var_r4;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *temp_r6;

    __typeof__(fn_80047DF4(arg0)) __m2c_bw1;
    __typeof__(fn_80044E8C(arg0)) __m2c_bw2;
    __typeof__(fn_8008C92C(arg0 + 0x80, (u32) (temp_r6 + 0x50), (u32) (temp_r6 + 0x80), (u32) (temp_r6 + 0x40), arg0, 6U, 0U, var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw3;
    __typeof__(fn_80066520((u32) &arg_sp18, (u32) &arg_sp40, 0U, 0x7FFU, lbl_8038794C)) __m2c_bw4;
    if ((u8) M2C_FIELD(arg0, u8 *, 0xE6) < 4U) {
        fn_80016560(2U, 0U, -0x100U);
        M2C_FIELD(arg0, s16 *, 0x262) = 0;
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) && ((s32) M2C_FIELD(&lbl_802B2B40, s32 *, 0x6C) >= (s32) (M2C_FIELD(arg0, s32 *, 0x3A0) - 3))) {
            M2C_FIELD(arg0, s8 *, 0x260) = 1;
        }
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x274);
        if (temp_f2 > lbl_80387918) {
            M2C_FIELD(arg0, f32 *, 0x274) = (f32) (temp_f2 - lbl_80385B08);
        }
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x278);
        if (temp_f2_2 > lbl_80387918) {
            M2C_FIELD(arg0, f32 *, 0x278) = (f32) (temp_f2_2 - lbl_80385B08);
        }
        temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x27C);
        if (temp_f2_3 > lbl_80387918) {
            M2C_FIELD(arg0, f32 *, 0x27C) = (f32) (temp_f2_3 - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x27C) == lbl_80387918) {
                M2C_FIELD(arg0, s8 *, 0x314) = 0;
            }
            M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) | 0x40);
        } else {
            M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) & ~0x40);
        }
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x270);
        { f32 var_lim = lbl_80387918; f32 *var_dec = &lbl_80385B08;
    if (temp_f1 > var_lim) { M2C_FIELD(arg0, f32 *, 0x270) = (f32) (temp_f1 - *var_dec);
        }
        M2C_FIELD(arg0, f32 *, 0x2E8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E8) + lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x2E8) > lbl_80387938) {
            M2C_FIELD(arg0, s8 *, 0x2EC) = 0;
        }
        if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4) {
            temp_r4 = M2C_FIELD(arg0, void **, 0x300);
            if ((u8) M2C_FIELD(temp_r4, u8 *, 0x130) == 0) {
                M2C_FIELD(temp_r4, u8 *, 0x130) = 1U;
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u8 *, 0x131) = (u8) M2C_FIELD(arg0, u8 *, 0x156);
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u8 *, 0x132) = (u8) M2C_FIELD(arg0, u8 *, 0x157);
                M2C_FIELD(arg0, u8 *, 0x156) = 0U;
                M2C_FIELD(arg0, u8 *, 0x157) = 0U;
                fn_8004827C((s32) arg0);
            }
            goto block_65;
        }
        temp_r3 = M2C_FIELD(arg0, void **, 0x300);
        if ((u8) M2C_FIELD(temp_r3, u8 *, 0x130) != 0) {
            M2C_FIELD(temp_r3, u8 *, 0x130) = 0U;
            M2C_FIELD(arg0, u8 *, 0x156) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u8 *, 0x131);
            M2C_FIELD(arg0, u8 *, 0x157) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), u8 *, 0x132);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5) {
            temp_r3_2 = M2C_FIELD(arg0, void **, 0x300);
            if ((u8) M2C_FIELD(temp_r3_2, u8 *, 0xA0) != 0) {
                M2C_FIELD(temp_r3_2, u8 *, 0xA0) = 0U;
                temp_r3_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s32 *, 0xA4);
                if ((temp_r3_3 >= 0) && (fn_80090D98((u32) temp_r3_3) != 0)) {
                    M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s32 *, 0xA4) = fn_80091020((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s32 *, 0xA4), lbl_80387918);
                }
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s32 *, 0xA4) = fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x10CU, 0U, 0U, 0U, lbl_80387934, lbl_80387918, ((s32)0), ((s32)0));
            }
        }
        if ((s32) M2C_FIELD(&lbl_802B2B40, s32 *, 0x6C) < (s32) (M2C_FIELD(arg0, s32 *, 0x3A0) - 1)) {
            fn_80106FBC(&lbl_802B2B40);
        }
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 3) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 4) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x12) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x1F)) {
            var_f1 = lbl_8038793C;
            M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0x64);
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x118);
            if ((temp_f0 > var_f1) != 0) {

            } else {
                var_f1 = temp_f0;
            }
            M2C_FIELD(arg0, f32 *, 0x114) = var_f1;
            var_f0 = lbl_80387940;
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x118);
            if ((var_f0 > temp_f1_2) != 0) {

            } else {
                var_f0 = temp_f1_2;
            }
            M2C_FIELD(arg0, f32 *, 0x11C) = var_f0;
        }
        fn_800474F0(arg0, ((s32)0), ((s32)0), ((s32)0));
        if (((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) && (temp_r0 = M2C_FIELD(arg0, s32 *, 0x34), ((temp_r0 < 0) == 0)) && (temp_r0 <= 2)) {
            fn_800481A4((void *) arg0, 1);
        } else {
            fn_800481A4((void *) arg0, 0);
        }
        temp_f1_3 = fn_8004A61C(arg0);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x34);
        if (temp_r0_2 != 2) {
            if (temp_r0_2 < 2) {
                if (temp_r0_2 != 0) {
                    if (temp_r0_2 < 0) {

                    } else {
                        fn_800520A0(arg0, temp_f1_3, ((s32)0), ((s32)0), ((s32)0));
                    }
                } else {
                    fn_80052A60(arg0, temp_f1_3, ((s32)0), ((s32)0), ((s32)0));
                }
            } else if (temp_r0_2 < 4) {
                fn_80051ACC(arg0);
            }
        } else {
            fn_80052710(arg0);
        }
        temp_r3_4 = M2C_FIELD(arg0, s32 *, 0);
        if ((u32) (temp_r3_4 + 0x10000) != 0xFFFF) {
            fn_80107104(temp_r3_4);
            var_r4 = 0;
            if ((M2C_FIELD(arg0, s16 *, 0x384) == 0) && (M2C_FIELD(arg0, f32 *, 0x380) > lbl_80387934)) {
                var_r4 = 1;
            }
            fn_800482C4((void *) arg0, (s32) var_r4);
            __m2c_bw1 = (fn_80047DF4(arg0));
            var_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
            temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x34);
            if ((temp_r0_3 >= 0) && (temp_r0_3 <= 2)) {
                __m2c_bw2 = (fn_80044E8C(arg0));
                var_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
            }
            temp_r6 = M2C_FIELD(arg0, void **, 0x300);
            temp_r5 = M2C_FIELD(arg0, void **, 0x300);
            __m2c_bw3 = (fn_8008C92C(arg0 + 0x80, (u32) (temp_r6 + 0x50), (u32) (temp_r6 + 0x80), (u32) (temp_r6 + 0x40), arg0, 6U, 0U, var_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            fn_8008C92C(arg0 + 0x80, (u32) (temp_r5 + 0x68), (u32) (temp_r5 + 0x8C), (u32) &arg_sp30, arg0, 6U, 1U, (*( f32 *)(void *)&__m2c_bw3), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_65:
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 5U) && ((s32) M2C_FIELD(&lbl_802B2B40, s32 *, 0x6C) >= (s32) (M2C_FIELD(arg0, s32 *, 0x3A0) - 2)) && (fn_8001D1FC() == 0)) {
                temp_r3_5 = M2C_FIELD(arg0, s16 *, 0x268);
                var_r0 = 1;
                if (temp_r3_5 >= 1) {
                    var_r0 = temp_r3_5;
                }
                M2C_FIELD(arg0, s16 *, 0x268) = var_r0;
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 2) {
                    fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0U, 0xFFU, 0U, lbl_80387944, ((s32)0), ((s32)0), ((s32)0));
                }
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
                    fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0U, 0xFFU, 0U, lbl_80387948, ((s32)0), ((s32)0), ((s32)0));
                    fn_8001CE78();
                }
            }
            fn_80046568((s32) arg0);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) {
                arg_sp18 = M2C_FIELD(arg0, f32 *, 0x70);
                arg_sp1C = M2C_FIELD(arg0, f32 *, 0x74);
  temp_f31 = (M2C_FIELD(arg0, f32 *, 0x110) / lbl_8038794C) * lbl_80387950;
                 arg_sp20 = M2C_FIELD(arg0, f32 *, 0x78);
                __m2c_bw4 = (fn_80066520((u32) &arg_sp18, (u32) &arg_sp40, 0U, 0x7FFU, lbl_8038794C));
                temp_f1_4 = (*( f32 *)(void *)&__m2c_bw4);
                arg_sp1C = temp_f1_4;
                arg_sp18 += lbl_80387954 * M2C_FIELD(arg0, f32 *, 0x60);
                temp_f5 = M2C_FIELD(arg0, f32 *, 0x68);
                arg_sp20 += lbl_80387954 * temp_f5;
                temp_f4 = M2C_FIELD(arg0, f32 *, 0x74);
                fn_800CB6B0((u32) &arg_sp10, (u32) (M2C_FIELD(arg0, u8 **, 0x300) + 0x138), arg0, (u32) &arg_sp18, (u32) arg_sp44, ((u32) ((s32)0) >> 0x1EU) & 1, 1U, 0U, temp_f31, lbl_80387954, temp_f4 - (f32) temp_f1_4, temp_f4, temp_f5);
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x156) != 0) {
                fn_8008E61C(M2C_FIELD(arg0, s32 *, 0xA8), arg0 + 0x40);
            }
        }
        fn_80016388(2U, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
}
