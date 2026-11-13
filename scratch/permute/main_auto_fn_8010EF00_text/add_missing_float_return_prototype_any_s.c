#include "types.h"
extern u32 sp10;
extern u32 spC;
extern u32 sp40;
extern u32 sp3C;
extern u32 sp28;

f32 fn_800159AC(s32, s32);                          /* extern */
extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A2E0;
extern f32 lbl_8038A2E4;
extern const f32 lbl_8038A2E8;
extern f32 lbl_8038A2EC;
extern const f32 lbl_8038A2F4;
extern f32 lbl_8038A2F8;
extern const f64 lbl_8038A300;

u32 fn_8010EF00(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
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
    u32 var_r29;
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
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r29_2;
    s32 var_r30;
    f32 temp_f1_3;
    u32 var_r30_2;
    void *temp_r3;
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
    temp_r3 = M2C_FIELD(arg0, void **, 0xC0);
    if (temp_r3 != NULL) {
        M2C_FIELD(arg0, u8 *, 0x245) = (u8) M2C_FIELD(temp_r3, u8 *, 0x145);
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x220);
    switch (temp_r0) {                              /* irregular */
    case 0:
        if ((s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), u8 *, 0x144) != 0) {
            M2C_FIELD(arg0, s32 *, 0x224) = 3;
            M2C_FIELD(arg0, s32 *, 0x220) = 1;
        }
        break;
    case 1:
        temp_r8 = M2C_FIELD(arg0, void **, 0xC4);
        var_r30 = 0;
        var_r29 = 0;
        temp_f10 = M2C_FIELD(arg0, f32 *, 0x84);
        temp_f9 = M2C_FIELD(arg0, f32 *, 0x80);
        temp_f11 = M2C_FIELD(arg0, f32 *, 0x88);
        temp_f26 = temp_f9 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x18) / lbl_8038A2F4);
        temp_f29 = temp_f9 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1A) / lbl_8038A2F4);
        temp_f27 = (temp_f10 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1C) / lbl_8038A2F4)) - lbl_8038A2F8;
        temp_f30 = temp_f10 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1E) / lbl_8038A2F4);
        temp_f28 = temp_f11 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x20) / lbl_8038A2F4);
        temp_f31 = temp_f11 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x22) / lbl_8038A2F4);
        do {
            fn_8001DA20(var_r29, (u32) &sp1C);
            if ((temp_f26 < sp1C) && (sp1C < temp_f29) && (temp_f27 < sp20) && (sp20 < temp_f30) && (temp_f28 < sp24) && (sp24 < temp_f31)) {
                var_r30 = 1;
            }
            var_r29 += 1;
        } while ((s32) var_r29 < 4);
        if (var_r30 != 0) {
            M2C_FIELD(arg0, s32 *, 0x220) = 5;
        } else {
            M2C_FIELD(arg0, s32 *, 0x22C) = (s32) (M2C_FIELD(arg0, s32 *, 0x22C) + 1);
            sp58 = 0x43300000;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x22C) * (M2C_FIELD(arg0, f32 *, 0x1C0) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A0));
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x22C) * (M2C_FIELD(arg0, f32 *, 0x1C4) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A4));
            temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x22C);
            sp5C = temp_r3_2 ^ 0x80000000;
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x1C8) / (f32) M2C_FIELD(arg0, s32 *, 0x228);
            temp_f2 = (f32) temp_r3_2;
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((temp_f2 * temp_f1) + M2C_FIELD(arg0, f32 *, 0x1A8));
            if ((s32) M2C_FIELD(arg0, s32 *, 0x22C) >= (s32) M2C_FIELD(arg0, s32 *, 0x228)) {
                M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
                M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
                M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
                if ((s8) M2C_FIELD(arg0, u8 *, 0x1E0) == 0) {
                    M2C_FIELD(arg0, s32 *, 0x194) = (s32) (M2C_FIELD(arg0, s32 *, 0x194) + 1);
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x194) >= (s32) M2C_FIELD(arg0, s32 *, 0x190)) {
                        M2C_FIELD(arg0, s32 *, 0x224) = 1;
                        M2C_FIELD(arg0, s32 *, 0x220) = 3;
                        M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
                    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x20C) == 1) {
                        M2C_FIELD(arg0, s32 *, 0x224) = 1;
                        M2C_FIELD(arg0, s32 *, 0x220) = 4;
                        M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
                    } else {
                        M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
                        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
                        M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
                        M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x50);
                        M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x54);
                        M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x58);
                        M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, 0x92);
                        M2C_FIELD(arg0, s32 *, 0x228) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1, temp_f2, (f32) M2C_BITWISE(f64, sp58), (f32) lbl_8038A300)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
                        if ((s32) M2C_FIELD(arg0, s32 *, 0x228) <= 1) {
                            M2C_FIELD(arg0, s32 *, 0x228) = 1;
                        }
                        M2C_FIELD(arg0, s32 *, 0x22C) = 0;
                    }
                } else {
                    fn_8010FD04(arg0);
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x20C) == 1) {
                        M2C_FIELD(arg0, s32 *, 0x220) = 4;
                        M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
                    }
                }
            }
        }
        break;
    case 5:
        temp_r8_2 = M2C_FIELD(arg0, void **, 0xC4);
        var_r29_2 = 0;
        var_r30_2 = 0;
        temp_f10_2 = M2C_FIELD(arg0, f32 *, 0x84);
        temp_f9_2 = M2C_FIELD(arg0, f32 *, 0x80);
        temp_f11_2 = M2C_FIELD(arg0, f32 *, 0x88);
        temp_f31_2 = temp_f9_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x18) / lbl_8038A2F4);
        temp_f28_2 = temp_f9_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1A) / lbl_8038A2F4);
        temp_f30_2 = (temp_f10_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1C) / lbl_8038A2F4)) - lbl_8038A2F8;
        temp_f27_2 = temp_f10_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1E) / lbl_8038A2F4);
        temp_f29_2 = temp_f11_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x20) / lbl_8038A2F4);
        temp_f26_2 = temp_f11_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x22) / lbl_8038A2F4);
        do {
            fn_8001DA20(var_r30_2, (u32) &sp10);
            if ((temp_f31_2 < sp10) && (sp10 < temp_f28_2) && (temp_f30_2 < sp14) && (sp14 < temp_f27_2) && (temp_f29_2 < sp18) && (sp18 < temp_f26_2)) {
                var_r29_2 = 1;
            }
            var_r30_2 += 1;
        } while ((s32) var_r30_2 < 4);
        if (var_r29_2 == 0) {
            M2C_FIELD(arg0, s32 *, 0x220) = 1;
        }
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x22C) = (s32) (M2C_FIELD(arg0, s32 *, 0x22C) + 1);
        sp58 = 0x43300000;
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x22C) * (M2C_FIELD(arg0, f32 *, 0x1C0) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A0));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x22C) * (M2C_FIELD(arg0, f32 *, 0x1C4) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A4));
        temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x22C);
        sp5C = temp_r3_3 ^ 0x80000000;
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x1C8) / (f32) M2C_FIELD(arg0, s32 *, 0x228);
        temp_f2_2 = (f32) temp_r3_3;
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) ((temp_f2_2 * temp_f1_2) + M2C_FIELD(arg0, f32 *, 0x1A8));
        if ((s32) M2C_FIELD(arg0, s32 *, 0x22C) >= (s32) M2C_FIELD(arg0, s32 *, 0x228)) {
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
            M2C_FIELD(arg0, s32 *, 0x194) = (s32) (M2C_FIELD(arg0, s32 *, 0x194) - 1);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x194) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x224) = 2;
                M2C_FIELD(arg0, s32 *, 0x220) = 3;
                M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
            } else if ((s32) M2C_FIELD(arg0, s32 *, 0x20C) == 1) {
                M2C_FIELD(arg0, s32 *, 0x224) = 2;
                M2C_FIELD(arg0, s32 *, 0x220) = 4;
                M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
            } else {
                M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
                M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
                M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
                M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x50);
                M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x4C);
                M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x48);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, -0xE);
                M2C_FIELD(arg0, s32 *, 0x228) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_2, temp_f2_2, (f32) M2C_BITWISE(f64, sp58), (f32) lbl_8038A300)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
                if ((s32) M2C_FIELD(arg0, s32 *, 0x228) <= 1) {
                    M2C_FIELD(arg0, s32 *, 0x228) = 1;
                }
                M2C_FIELD(arg0, s32 *, 0x22C) = 0;
            }
        }
        break;
    case 3:
        temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x21C);
        M2C_FIELD(arg0, f32 *, 0x21C) = (f32) (temp_f2_3 - lbl_80385B08);
        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x21C);
        if (temp_f1_3 < lbl_8038A2E0) {
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x224);
            if (temp_r0_2 == 1) {
                M2C_FIELD(arg0, s32 *, 0x220) = 2;
                M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
                M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
                M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
                M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x50);
                M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x4C);
                M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x48);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, -0xE);
                M2C_FIELD(arg0, s32 *, 0x228) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_3, temp_f2_3, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
                if ((s32) M2C_FIELD(arg0, s32 *, 0x228) <= 1) {
                    M2C_FIELD(arg0, s32 *, 0x228) = 1;
                }
                M2C_FIELD(arg0, s32 *, 0x22C) = 0;
            } else if (temp_r0_2 == 2) {
                M2C_FIELD(arg0, s32 *, 0x220) = 1;
                M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
                M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
                M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
                M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x50);
                M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x54);
                M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x58);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, 0x92);
                M2C_FIELD(arg0, s32 *, 0x228) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_3, temp_f2_3, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
                if ((s32) M2C_FIELD(arg0, s32 *, 0x228) <= 1) {
                    M2C_FIELD(arg0, s32 *, 0x228) = 1;
                }
                M2C_FIELD(arg0, s32 *, 0x22C) = 0;
            }
        }
        break;
    case 4:
        temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x21C);
        M2C_FIELD(arg0, f32 *, 0x21C) = (f32) (temp_f2_4 - lbl_80385B08);
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x21C);
        if (temp_f1_4 < lbl_8038A2E0) {
            if ((s32) M2C_FIELD(arg0, u8 *, 0x1E0) == 1) {
                M2C_FIELD(arg0, s32 *, 0x220) = 1;
            } else {
                temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x224);
                if (temp_r0_3 == 1) {
                    M2C_FIELD(arg0, s32 *, 0x220) = 1;
                    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
                    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
                    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
                    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x50);
                    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x54);
                    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x58);
                    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, 0x92);
                    M2C_FIELD(arg0, s32 *, 0x228) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_4, temp_f2_4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x228) <= 1) {
                        M2C_FIELD(arg0, s32 *, 0x228) = 1;
                    }
                    M2C_FIELD(arg0, s32 *, 0x22C) = 0;
                } else if (temp_r0_3 == 2) {
                    M2C_FIELD(arg0, s32 *, 0x220) = 2;
                    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
                    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
                    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
                    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x50);
                    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x4C);
                    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x48);
                    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, -0xE);
                    M2C_FIELD(arg0, s32 *, 0x228) = (s32) (M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1_4, temp_f2_4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x228) <= 1) {
                        M2C_FIELD(arg0, s32 *, 0x228) = 1;
                    }
                    M2C_FIELD(arg0, s32 *, 0x22C) = 0;
                }
            }
        }
        break;
    default:
        M2C_FIELD(arg0, s32 *, 0x220) = 3;
        break;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1E1) == 0) {
        temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x220);
        if (temp_r0_4 == 1) {
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + ((s32) M2C_FIELD(arg0, s32 *, 0x1D8) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + ((s32) M2C_FIELD(arg0, s32 *, 0x1D0) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + ((s32) M2C_FIELD(arg0, s32 *, 0x1D4) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
        } else if (temp_r0_4 == 2) {
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) - ((s32) M2C_FIELD(arg0, s32 *, 0x1D8) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - ((s32) M2C_FIELD(arg0, s32 *, 0x1D0) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) - ((s32) M2C_FIELD(arg0, s32 *, 0x1D4) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
        }
    }
    sp40 = M2C_FIELD(arg0, f32 *, 0x80);
    sp44 = M2C_FIELD(arg0, f32 *, 0x84);
    sp48 = M2C_FIELD(arg0, f32 *, 0x88);
    fn_800FACA8(&sp40, arg0 + 0x1E4, arg0 + 0x1F0, arg0 + 0x200);
    fn_8015D840(sp40, sp44, sp48, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    sp28 = M2C_FIELD(arg0, s32 *, 0x90);
    sp2C = M2C_FIELD(arg0, s32 *, 0x94);
    sp30 = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB840(&sp28);
    var_f1 = M2C_BITWISE(f32, fn_8015D25C(M2C_ERROR(/* Read from unset register $f1 */)));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x23C) != 0) {
        /* add `extern f32 fn_800159AC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_f1 = fn_800159AC(arg0 + 0xD0, arg0 + 0x40);
    }
    return fn_8008C92C((u32) &sp40, arg0 + 0x260, arg0 + 0x278, arg0 + 0x250, 0U, 6U, 0U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
}
