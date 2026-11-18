#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 sp14;
extern u32 sp24;

M2C_UNK memcpy(void *, void *, M2C_UNK);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_1F4;
__declspec(section ".data") extern f32 lbl_12_rodata_234;
__declspec(section ".data") extern f32 lbl_12_rodata_23C;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern f32 lbl_12_rodata_244;
__declspec(section ".data") extern f32 lbl_12_rodata_254;
__declspec(section ".data") extern f32 lbl_12_rodata_278;
__declspec(section ".data") extern f64 lbl_12_rodata_298;
__declspec(section ".data") extern f32 lbl_12_rodata_2C8;
__declspec(section ".data") extern f32 lbl_12_rodata_2CC;
__declspec(section ".data") extern f32 lbl_12_rodata_2D0;
__declspec(section ".data") extern f32 lbl_12_rodata_2D4;
__declspec(section ".data") extern f32 lbl_12_rodata_2D8;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_3924(u8 * __restrict arg0) {
    u16 __attribute__((aligned(16))) s0;
    u8 *self = arg0;
    u8 temp_r0;
    u16 sp3C;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    f32 temp_f3;
    s32 sp1C;
    s32 sp18;
    f32 temp_f2;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    s32 sp10;
    s32 sp20;
    f32 var_f0;
    s32 var_ctr;
    s32 var_r6;
    u16 temp_r3;
    s32 sp38;
    void *temp_r5;
    u8 *var_r4;

    if ((s8) M2C_FIELD(self, u8 *, 0x1F0) == 0) {
        memcpy(self + 0x230, self + 0x40, 0x80);
    }
    if ((s32) M2C_FIELD(self, u8 *, 0xFE) == 1) {
        temp_r0 = M2C_FIELD(self, u8 *, 0x1F0);
        switch ((s8) temp_r0) {                     /* irregular */
        default:
        case 0:
            fn_80122B14((u32) self);
            M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) | 2);
            fn_80124060((u32) self, (u32) (self + 0x80), 0x41U, M2C_FIELD(&lbl_80223CE8, f32 *, 0xF38));
            goto block_26;
        case 1:
            var_r4 = self;
            var_r6 = 0;
            for (var_ctr = 0; var_ctr < 5; var_ctr++) {
                temp_r5 = M2C_FIELD(var_r4, void **, 0x2B0);
                if (temp_r5 != NULL) {
                    if ((u32) M2C_FIELD(temp_r5, u32 *, 0) == (u32) M2C_FIELD(var_r4, u32 *, 0x2B4)) {
                        if ((s8) M2C_FIELD(temp_r5, u8 *, 0x378) == (s8) M2C_FIELD(temp_r5, u8 *, 0x379)) {
                            var_r6 += 1;
                        }
                    } else {
                        var_r6 += 1;
                    }
                }
                var_r4 += 8;
            }
            if (var_r6 == 5) {
                M2C_FIELD(self, u8 *, 0x1F0) = 2U;
                fn_8009145C(0x47U, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_240, lbl_12_rodata_234);
                sp38 = M2C_FIELD(&lbl_12_rodata_1F4, s32 *, 0);
                sp3C = M2C_FIELD(&lbl_12_rodata_1F4, u16 *, 4);
                fn_800D335C((u32) &sp20, 0U, 0U, 0x225U, (u32) (self + 0x70), (u32) &sp38, 0U, 1U, lbl_12_rodata_244);
                *((s32 *) &sp30) = sp20;
                sp34 = sp24;
                sp18 = sp20;
                sp1C = sp24;
                fn_800D2044((u32) &sp18, 1U);
            }
            goto block_26;
        case 2:
            M2C_FIELD(self, f32 *, 0x184) = (f32) -((lbl_12_rodata_2C8 * lbl_80385B08) - M2C_FIELD(self, f32 *, 0x184));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(self, f32 *, 0x184) == lbl_12_rodata_234) {
                M2C_FIELD(self, f32 *, 0x184) = (f32) lbl_12_rodata_234;
                if ((u16) M2C_FIELD(self, u16 *, 8) == 0) {
                    M2C_FIELD(self, u8 *, 0x1F0) = 3U;
                } else {
                    fn_8003CE84((u32) &lbl_802B2900, (u32) self);
                }
            }
            goto block_26;
        case 3:
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
            return;
        }
    } else {
        fn_801243BC(self + 0xE8);
        fn_8008C92C((u32) (self + 0x80), (u32) (self + 0x1A0), (u32) (self + 0x1B8), (u32) (self + 0x190), (u32) self, 6U, 0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
block_26:
        if ((s8) M2C_FIELD(self, u8 *, 0x1F0) == 0) {
            temp_r3 = M2C_FIELD(self, u16 *, 0x100);
            if (temp_r3 & 0x4000) {
                if (temp_r3 & 0x2000) {
                    fn_8009145C(0x47U, (u32) (self + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_240, lbl_12_rodata_234);
                    fn_800D335C((u32) &sp10, 0U, 0U, 0x228U, (u32) (self + 0x70), 0U, 0U, 1U, lbl_12_rodata_254);
                    sp28 = sp10;
                    sp2C = sp14;
                    sp8 = sp10;
                    spC = sp14;
                    fn_800D2044((u32) &sp8, 1U);
                    M2C_FIELD(self, u16 *, 0x100) = (u16) (M2C_FIELD(self, u16 *, 0x100) & 0xFFFFDFFF);
                    M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
                    return;
                }
                M2C_FIELD(self, u8 *, 0x1F0) = 1U;
                M2C_FIELD(self, u16 *, 6) = (u16) (M2C_FIELD(self, u16 *, 6) & 0xFFFFFFFD);
            }
        } else {
            fn_801243BC(self + 0xE8);
            if ((s32) M2C_FIELD(self, u8 *, 0x1F0) == 2) {
                var_f0 = lbl_12_rodata_240;
            } else {
                var_f0 = lbl_12_rodata_278;
            }
            M2C_FIELD(self, f32 *, 0x84) = (f32) -((lbl_12_rodata_23C * lbl_80385B08) - M2C_FIELD(self, f32 *, 0x84));
            M2C_FIELD(self, s32 *, 0x90) = (s32) -((lbl_12_rodata_2CC * lbl_80385B08 * var_f0) - (f32) M2C_FIELD(self, s32 *, 0x90));
            M2C_FIELD(self, s32 *, 0x98) = (s32) -((lbl_12_rodata_2D0 * (lbl_80385B08 * var_f0)) - (f32) M2C_FIELD(self, s32 *, 0x98));
            M2C_FIELD(self, f32 *, 0x274) = (f32) -((lbl_80385B08 * lbl_12_rodata_2D4) - M2C_FIELD(self, f32 *, 0x274));
            temp_f3 = lbl_12_rodata_2CC * lbl_80385B08;
            M2C_FIELD(self, s32 *, 0x280) = (s32) ((temp_f3 * var_f0) + (f32) M2C_FIELD(self, s32 *, 0x280));
            temp_f2 = lbl_12_rodata_2D8 * lbl_80385B08;
            temp_f1 = (f32) M2C_FIELD(self, s32 *, 0x288);
            M2C_FIELD(self, s32 *, 0x288) = (s32) ((temp_f2 * var_f0) + temp_f1);
            fn_8008C92C((u32) (self + 0x80), (u32) (self + 0x1A0), (u32) (self + 0x1B8), (u32) (self + 0x190), (u32) self, 6U, 0U, temp_f1, temp_f2, temp_f3, lbl_12_rodata_2D4, (f32) lbl_12_rodata_298, lbl_12_rodata_2CC, M2C_ERROR(/* Read from unset register $f7 */));
        }
    }
}
