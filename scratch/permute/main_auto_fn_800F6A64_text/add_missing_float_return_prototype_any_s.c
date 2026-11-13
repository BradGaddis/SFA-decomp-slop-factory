#include "types.h"

f32 fn_800159AC(s32, s32);                          /* extern */
extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;
extern const f32 lbl_80389B70;
extern f32 lbl_80389B74;
extern const f32 lbl_80389B78;
extern f32 lbl_80389B7C;
extern const f64 lbl_80389B98;
extern volatile f32 lbl_80389BA0;
extern const f32 lbl_80389BA4;

u32 fn_800F6A64(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    s32 sp5C;
    s32 sp58;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    f32 sp1C;
    f32 sp10;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f1;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r29_2;
    s32 var_r30;
    u32 var_r29;
    u32 var_r30_2;
    void *temp_r8;
    void *temp_r8_2;

    u32 saved_reg_f28;
    u32 saved_reg_f27;
    u32 saved_reg_f26;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    u32 saved_reg_r29;
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 sp20;
    u32 sp14;
    u32 sp24;
    u32 sp18;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x60) = (f64) saved_reg_f26;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x64) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x68) = (s32) saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x6C) = (s32) saved_reg_r29;
    fn_8015D1C4();
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1C0);
    switch (temp_r0) {                              /* irregular */
    case 0:
        temp_r8 = M2C_FIELD(arg0, void **, 0xE0);
        var_r30 = 0;
        var_r29 = 0;
        temp_f10 = M2C_FIELD(arg0, f32 *, 0x84);
        temp_f9 = M2C_FIELD(arg0, f32 *, 0x80);
        temp_f11 = M2C_FIELD(arg0, f32 *, 0x88);
        temp_f26 = temp_f9 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x18) / lbl_80389BA0);
        temp_f29 = temp_f9 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1A) / lbl_80389BA0);
        temp_f27 = (temp_f10 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1C) / lbl_80389BA0)) - lbl_80389BA4;
        temp_f30 = temp_f10 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1E) / lbl_80389BA0);
        temp_f28 = temp_f11 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x20) / lbl_80389BA0);
        temp_f31 = temp_f11 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x22) / lbl_80389BA0);
        do {
            fn_8001DA20(var_r29, (u32) &sp1C);
            if ((temp_f26 < sp1C) && (sp1C < temp_f29) && (temp_f27 < sp20) && (sp20 < temp_f30) && (temp_f28 < sp24) && (sp24 < temp_f31)) {
                var_r30 = 1;
            }
            var_r29 += 1;
        } while ((s32) var_r29 < 4);
        if (var_r30 != 0) {
            M2C_FIELD(arg0, s32 *, 0x1C0) = 4;
        } else {
            M2C_FIELD(arg0, s32 *, 0x1CC) = (s32) (M2C_FIELD(arg0, s32 *, 0x1CC) + 1);
            sp58 = 0x43300000;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x1CC) * (M2C_FIELD(arg0, f32 *, 0x160) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x140));
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x1CC) * (M2C_FIELD(arg0, f32 *, 0x164) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x144));
            temp_r3 = M2C_FIELD(arg0, s32 *, 0x1CC);
            sp5C = temp_r3 ^ 0x80000000;
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x168) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8);
            temp_f2 = (f32) temp_r3;
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((temp_f2 * temp_f1) + M2C_FIELD(arg0, f32 *, 0x148));
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1CC) >= (s32) M2C_FIELD(arg0, s32 *, 0x1C8)) {
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
                if ((s8) M2C_FIELD(arg0, u8 *, 0x180) == 0) {
                    M2C_FIELD(arg0, s32 *, 0x134) = (s32) (M2C_FIELD(arg0, s32 *, 0x134) + 1);
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x134) >= (s32) M2C_FIELD(arg0, s32 *, 0x130)) {
                        M2C_FIELD(arg0, s32 *, 0x1C4) = 0;
                        M2C_FIELD(arg0, s32 *, 0x1C0) = 2;
                        M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
                    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x1AC) == 1) {
                        M2C_FIELD(arg0, s32 *, 0x1C4) = 0;
                        M2C_FIELD(arg0, s32 *, 0x1C0) = 3;
                        M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
                    } else {
                        M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
                        M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
                        M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
                        M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x50);
                        M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x54);
                        M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x58);
                        M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, 0x92);
                        M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1, temp_f2, (f32) M2C_BITWISE(f64, sp58), (f32) lbl_80389B98)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
                        if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) <= 1) {
                            M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
                        }
                        M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
                    }
                } else {
                    fn_800F675C(arg0);
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x1AC) == 1) {
                        M2C_FIELD(arg0, s32 *, 0x1C0) = 3;
                        M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
                    }
                }
            }
        }
        break;
    case 4:
        temp_r8_2 = M2C_FIELD(arg0, void **, 0xE0);
        var_r29_2 = 0;
        var_r30_2 = 0;
        temp_f10_2 = M2C_FIELD(arg0, f32 *, 0x84);
        temp_f9_2 = M2C_FIELD(arg0, f32 *, 0x80);
        temp_f11_2 = M2C_FIELD(arg0, f32 *, 0x88);
        temp_f31_2 = temp_f9_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x18) / lbl_80389BA0);
        temp_f28_2 = temp_f9_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1A) / lbl_80389BA0);
        temp_f30_2 = (temp_f10_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1C) / lbl_80389BA0)) - lbl_80389BA4;
        temp_f27_2 = temp_f10_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1E) / lbl_80389BA0);
        temp_f29_2 = temp_f11_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x20) / lbl_80389BA0);
        temp_f26_2 = temp_f11_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x22) / lbl_80389BA0);
        do {
            fn_8001DA20(var_r30_2, (u32) &sp10);
            if ((temp_f31_2 < sp10) && (sp10 < temp_f28_2) && (temp_f30_2 < sp14) && (sp14 < temp_f27_2) && (temp_f29_2 < sp18) && (sp18 < temp_f26_2)) {
                var_r29_2 = 1;
            }
            var_r30_2 += 1;
        } while ((s32) var_r30_2 < 4);
        if (var_r29_2 == 0) {
            M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
        }
        break;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x1CC) = (s32) (M2C_FIELD(arg0, s32 *, 0x1CC) + 1);
        sp58 = 0x43300000;
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x1CC) * (M2C_FIELD(arg0, f32 *, 0x160) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x140));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x1CC) * (M2C_FIELD(arg0, f32 *, 0x164) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x144));
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x1CC);
        sp5C = temp_r3_2 ^ 0x80000000;
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x168) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8);
        temp_f2_2 = (f32) temp_r3_2;
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((temp_f2_2 * temp_f1_2) + M2C_FIELD(arg0, f32 *, 0x148));
        if ((s32) M2C_FIELD(arg0, s32 *, 0x1CC) >= (s32) M2C_FIELD(arg0, s32 *, 0x1C8)) {
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
            M2C_FIELD(arg0, s32 *, 0x134) = (s32) (M2C_FIELD(arg0, s32 *, 0x134) - 1);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x134) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x1C4) = 1;
                M2C_FIELD(arg0, s32 *, 0x1C0) = 2;
                M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
            } else if ((s32) M2C_FIELD(arg0, s32 *, 0x1AC) == 1) {
                M2C_FIELD(arg0, s32 *, 0x1C4) = 1;
                M2C_FIELD(arg0, s32 *, 0x1C0) = 3;
                M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
            } else {
                M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
                M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x50);
                M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x4C);
                M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x48);
                M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, -0xE);
                M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_2, temp_f2_2, (f32) M2C_BITWISE(f64, sp58), (f32) lbl_80389B98)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
                if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) <= 1) {
                    M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
                }
                M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
            }
        }
        break;
    case 2:
        temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x1BC);
        M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) (temp_f2_3 - lbl_80385B08);
        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x1BC);
        if (temp_f1_3 < lbl_80389B70) {
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x1C4);
            if (temp_r0_2 == 0) {
                M2C_FIELD(arg0, s32 *, 0x1C0) = 1;
                M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
                M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x50);
                M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x4C);
                M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x48);
                M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, -0xE);
                M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_3, temp_f2_3, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
                if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) <= 1) {
                    M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
                }
                M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
            } else if (temp_r0_2 == 1) {
                M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
                M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
                M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x50);
                M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x54);
                M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x58);
                M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, 0x92);
                M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_3, temp_f2_3, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
                if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) <= 1) {
                    M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
                }
                M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
            }
        }
        break;
    case 3:
        temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x1BC);
        M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) (temp_f2_4 - lbl_80385B08);
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x1BC);
        if (lbl_80389B70 > temp_f1_4) {
            if ((s32) M2C_FIELD(arg0, u8 *, 0x180) == 1) {
                M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
            } else {
                temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x1C4);
                if (!temp_r0_3) {
                    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
                    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
                    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
                    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
                    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x50);
                    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x54);
                    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x58);
                    M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, 0x92);
                    M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_4, temp_f2_4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) <= 1) {
                        M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
                    }
                    M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
                } else if (temp_r0_3 == 1) {
                    M2C_FIELD(arg0, s32 *, 0x1C0) = 1;
                    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
                    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
                    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
                    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x50);
                    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x4C);
                    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x48);
                    M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, -0xE);
                    M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_4, temp_f2_4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) <= 1) {
                        M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
                    }
                    M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
                }
            }
        }
        break;
    default:
        M2C_FIELD(arg0, s32 *, 0x1C0) = 2;
        break;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x181) == 0) {
        temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x1C0);
        if (temp_r0_4 == 0) {
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + ((s32) M2C_FIELD(arg0, s32 *, 0x178) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + ((s32) M2C_FIELD(arg0, s32 *, 0x170) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + ((s32) M2C_FIELD(arg0, s32 *, 0x174) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
        } else if (temp_r0_4 == 1) {
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) - ((s32) M2C_FIELD(arg0, s32 *, 0x178) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - ((s32) M2C_FIELD(arg0, s32 *, 0x170) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) - ((s32) M2C_FIELD(arg0, s32 *, 0x174) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
        }
    }
    sp40 = M2C_FIELD(arg0, f32 *, 0x80);
    sp44 = M2C_FIELD(arg0, f32 *, 0x84);
    sp48 = M2C_FIELD(arg0, f32 *, 0x88);
    fn_800FACA8(&sp40, arg0 + 0x184, arg0 + 0x190, arg0 + 0x1A0);
    fn_8015D840(sp40, sp44, sp48, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    sp28 = M2C_FIELD(arg0, s32 *, 0x90);
    sp2C = M2C_FIELD(arg0, s32 *, 0x94);
    sp30 = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB840(&sp28);
    var_f1 = M2C_BITWISE(f32, fn_8015D25C(M2C_ERROR(/* Read from unset register $f1 */)));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1DC) != 0) {
        /* add `extern f32 fn_800159AC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_f1 = fn_800159AC(arg0 + 0xF0, arg0 + 0x40);
    }
    return fn_8008C92C((u32) &sp40, arg0 + 0x200, arg0 + 0x218, arg0 + 0x1F0, 0U, 6U, 0U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
}
