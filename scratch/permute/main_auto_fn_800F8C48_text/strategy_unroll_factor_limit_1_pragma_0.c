#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 saved_reg_lr;

__declspec(section ".data") extern M2C_UNK lbl_802158CC;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;
extern s8 lbl_80385E11;
extern f32 lbl_803862D0;
extern f32 lbl_803862D4;
extern const f32 lbl_80389BA8;
extern const f32 lbl_80389BB4;
extern const f32 lbl_80389BB8;
extern f32 lbl_80389BBC;
extern f64 lbl_80389BC8;

u32 fn_800F8C48(u32 arg0, f32 farg0) {
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 var_f1_2;
    f64 var_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r6;
    s32 temp_r6_2;
    void *__restrict temp_r3;
    void *__restrict temp_r7;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1EC);
    switch (temp_r0) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        fn_800FA944((lbl_80389BB4 / (f32) M2C_FIELD(arg0, s32 *, 0x210)) * (f32) M2C_FIELD(arg0, s32 *, 0x214), (f32) lbl_80389BC8, lbl_80389BB4, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x210) < (s32) M2C_FIELD(arg0, s32 *, 0x214)) {
            M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + 1);
            temp_r4 = M2C_FIELD(arg0, s32 *, 0x20C);
            if (temp_r4 >= (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8)) {
                M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
                M2C_FIELD(arg0, s32 *, 0x1EC) = 2;
            } else if ((temp_r4 != 1) && (M2C_FIELD(arg0, f32 *, 0x1E8) > lbl_80389BA8)) {
                M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
                M2C_FIELD(arg0, s32 *, 0x1EC) = 3;
            } else {
                temp_f1 = M2C_BITWISE(f32, fn_800FA5C8(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, M2C_BITWISE(f32, fn_800F9378(arg0)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                lbl_803862D0 = temp_f1;
                temp_f5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x38);
                lbl_803862D4 = temp_f5;
                M2C_FIELD(arg0, s32 *, 0x210) = (s32) (lbl_80389BB4 + ((f32) temp_f1 / (((lbl_80389BB8 * temp_f5) / lbl_80389BBC) / lbl_80385AF8)));
                M2C_FIELD(arg0, s32 *, 0x214) = 0;
                M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) + 1);
            }
        }
        break;
    case 1:
        temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x20C);
        if ((temp_r4_2 != 0) && (temp_r4_2 != (s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8) - 1)) && (M2C_FIELD(arg0, f32 *, 0x1E8) > lbl_80389BA8)) {
            M2C_FIELD(arg0, s32 *, 0x1F0) = 1;
            M2C_FIELD(arg0, s32 *, 0x1EC) = 3;
        }
        fn_800FA944((lbl_80389BB4 / (f32) M2C_FIELD(arg0, s32 *, 0x210)) * (f32) M2C_FIELD(arg0, s32 *, 0x214), (f32) lbl_80389BC8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        M2C_FIELD(arg0, s32 *, 0x214) = (s32) (M2C_FIELD(arg0, s32 *, 0x214) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x210) < (s32) M2C_FIELD(arg0, s32 *, 0x214)) {
            M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) - 1);
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x20C);
            if (temp_r0_2 < 0) {
                M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x200);
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s32 *, 0x204);
                M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x208);
                M2C_FIELD(arg0, s32 *, 0x1F0) = 1;
                M2C_FIELD(arg0, s32 *, 0x1EC) = 2;
            } else {
                temp_r7 = (void *)(M2C_FIELD(arg0, s32 *, 0x124) + (temp_r0_2 * 0x50));
                M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(temp_r7, f32 *, 0x24);
                sp14 = M2C_FIELD(&lbl_802158CC, s32 *, 0);
                M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(temp_r7, f32 *, 0x28);
                sp18 = M2C_FIELD(&lbl_802158CC, s32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(temp_r7, f32 *, 0x2C);
                sp1C = M2C_FIELD(&lbl_802158CC, s32 *, 8);
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x134);
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x138);
                M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(temp_r7, f32 *, 0);
                M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(temp_r7, f32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(temp_r7, f32 *, 8);
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(temp_r7, f32 *, 0x18);
                M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(temp_r7, f32 *, 0x1C);
                M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(temp_r7, f32 *, 0x20);
                M2C_FIELD(arg0, f32 *, 0x160) = (f32) M2C_FIELD(temp_r7, f32 *, 0xC);
                M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(temp_r7, f32 *, 0x10);
                M2C_FIELD(arg0, f32 *, 0x168) = (f32) M2C_FIELD(temp_r7, f32 *, 0x14);
                M2C_FIELD(arg0, s32 *, 0x170) = (s32) M2C_FIELD(temp_r7, s16 *, 0x30);
                M2C_FIELD(arg0, s32 *, 0x174) = (s32) M2C_FIELD(temp_r7, s16 *, 0x32);
                M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(temp_r7, s16 *, 0x34);
                M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) M2C_FIELD(temp_r7, s16 *, 0x42);
                if ((s32) M2C_FIELD(arg0, u8 *, 0x1A1) == 1) {
                    temp_r6 = M2C_FIELD(arg0, s32 *, 0x90) - M2C_FIELD(arg0, s32 *, 0x170);
                    temp_r4_3 = M2C_FIELD(arg0, s32 *, 0x94) - M2C_FIELD(arg0, s32 *, 0x174);
                    sp14 = temp_r6;
                    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x98) - M2C_FIELD(arg0, s32 *, 0x178);
                    M2C_FIELD(arg0, s32 *, 0x90) = temp_r6;
                    M2C_FIELD(arg0, s32 *, 0x94) = temp_r4_3;
                    sp18 = temp_r4_3;
                    sp1C = temp_r0_3;
                    M2C_FIELD(arg0, s32 *, 0x98) = temp_r0_3;
                }
                temp_f1_2 = M2C_BITWISE(f32, fn_800FA5C8(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, (f32) lbl_80389BC8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                lbl_803862D0 = temp_f1_2;
                temp_f5_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x38);
                lbl_803862D4 = temp_f5_2;
                M2C_FIELD(arg0, s32 *, 0x210) = (s32) (lbl_80389BB4 + ((f32) temp_f1_2 / (((lbl_80389BB8 * temp_f5_2) / lbl_80389BBC) / lbl_80385AF8)));
                M2C_FIELD(arg0, s32 *, 0x214) = 0;
            }
        }
        break;
    case 2:
        M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1E8) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x1E8) < lbl_80389BA8) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1F0) == 0) {
                M2C_FIELD(arg0, s32 *, 0x1EC) = 1;
                var_f1 = lbl_80389BC8;
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), s32 *, 8) - 1);
                temp_r3 = (void *)(M2C_FIELD(arg0, s32 *, 0x124) + (M2C_FIELD(arg0, s32 *, 0x20C) * 0x50));
                sp8 = M2C_FIELD(&lbl_802158CC, s32 *, 0);
                spC = M2C_FIELD(&lbl_802158CC, s32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(temp_r3, f32 *, 0x24);
                sp10 = M2C_FIELD(&lbl_802158CC, s32 *, 8);
                M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(temp_r3, f32 *, 0x28);
                M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(temp_r3, f32 *, 0x2C);
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x134);
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x138);
                M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(temp_r3, f32 *, 0);
                M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(temp_r3, f32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(temp_r3, f32 *, 8);
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
                M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
                M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(temp_r3, f32 *, 0x20);
                M2C_FIELD(arg0, f32 *, 0x160) = (f32) M2C_FIELD(temp_r3, f32 *, 0xC);
                M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(temp_r3, f32 *, 0x10);
                M2C_FIELD(arg0, f32 *, 0x168) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
                M2C_FIELD(arg0, s32 *, 0x170) = (s32) M2C_FIELD(temp_r3, s16 *, 0x30);
                M2C_FIELD(arg0, s32 *, 0x174) = (s32) M2C_FIELD(temp_r3, s16 *, 0x32);
                M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(temp_r3, s16 *, 0x34);
                M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) M2C_FIELD(temp_r3, s16 *, 0x42);
                if ((s32) M2C_FIELD(arg0, u8 *, 0x1A1) == 1) {
                    temp_r6_2 = M2C_FIELD(arg0, s32 *, 0x90) - M2C_FIELD(arg0, s32 *, 0x170);
                    temp_r4_4 = M2C_FIELD(arg0, s32 *, 0x94) - M2C_FIELD(arg0, s32 *, 0x174);
                    sp8 = temp_r6_2;
                    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x98) - M2C_FIELD(arg0, s32 *, 0x178);
                    M2C_FIELD(arg0, s32 *, 0x90) = temp_r6_2;
                    M2C_FIELD(arg0, s32 *, 0x94) = temp_r4_4;
                    spC = temp_r4_4;
                    sp10 = temp_r0_4;
                    M2C_FIELD(arg0, s32 *, 0x98) = temp_r0_4;
                }
            } else {
                M2C_FIELD(arg0, s32 *, 0x1EC) = 0;
                M2C_FIELD(arg0, s32 *, 0x20C) = 0;
                var_f1 = M2C_BITWISE(f64, fn_800F9378(arg0));
            }
            temp_f1_3 = M2C_BITWISE(f32, fn_800FA5C8(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, (f32) var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            lbl_803862D0 = temp_f1_3;
            temp_f5_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x38);
            lbl_803862D4 = temp_f5_3;
            M2C_FIELD(arg0, s32 *, 0x210) = (s32) (lbl_80389BB4 + ((f32) temp_f1_3 / (((lbl_80389BB8 * temp_f5_3) / lbl_80389BBC) / lbl_80385AF8)));
            M2C_FIELD(arg0, s32 *, 0x214) = 0;
        }
        break;
    case 3:
        M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1E8) - lbl_80385B08);
        var_f1_2 = M2C_FIELD(arg0, f32 *, 0x1E8);
        if (var_f1_2 < lbl_80389BA8) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1F0) == 0) {
                M2C_FIELD(arg0, s32 *, 0x1EC) = 0;
                var_f1_2 = M2C_BITWISE(f32, fn_800F9378(arg0));
            } else {
                M2C_FIELD(arg0, s32 *, 0x1EC) = 1;
            }
            temp_f1_4 = M2C_BITWISE(f32, fn_800FA5C8(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            lbl_803862D0 = temp_f1_4;
            temp_f5_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x120), f32 *, 0x38);
            lbl_803862D4 = temp_f5_4;
            M2C_FIELD(arg0, s32 *, 0x210) = (s32) (lbl_80389BB4 + ((f32) temp_f1_4 / (((lbl_80389BB8 * temp_f5_4) / lbl_80389BBC) / lbl_80385AF8)));
            M2C_FIELD(arg0, s32 *, 0x214) = 0;
        }
        break;
    default:
        M2C_FIELD(arg0, s32 *, 0x1EC) = 2;
        break;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x32) {
        temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x1EC);
        if (temp_r0_5 != 1) {
            if (temp_r0_5 < 1) {
                if (temp_r0_5 < 0) {
                    return (u32) &lbl_802A2B60;
                }
                lbl_80385E11 = 1;
                return (u32) &lbl_802A2B60;
            }
            /* Duplicate return node #43. Try simplifying control flow for better match */
            return (u32) &lbl_802A2B60;
        }
        lbl_80385E11 = 0;
        /* Duplicate return node #43. Try simplifying control flow for better match */
        return (u32) &lbl_802A2B60;
    }
    return (u32) &lbl_802A2B60;
}
