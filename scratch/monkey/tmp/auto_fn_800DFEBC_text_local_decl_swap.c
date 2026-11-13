#include "types.h"
extern u32 sp1AC;
extern u32 sp1A8;

u32 fn_800D38E4(void *);                            /* extern */
M2C_UNK fn_800E1554(f32 *, f32 *, M2C_UNK *);       /* extern */
M2C_UNK fn_800E16E0(f32 *, f32 *, f32 *);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D28CC;
__declspec(section ".data") extern M2C_UNK lbl_802D2918;
extern void *lbl_803861D8;
extern void *lbl_803861DC;
extern void *lbl_803861E0;
extern s32 lbl_803861E4;
extern const f32 lbl_803894F0;
extern const f32 lbl_803894F4;
extern const f32 lbl_80389520;
extern f32 lbl_80389524;
extern f32 lbl_8038952C;
extern const f32 lbl_80389534;
extern const f32 lbl_8038953C;
extern const f32 lbl_80389540;
extern const f32 lbl_80389544;

u32 fn_800DFEBC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 temp_r4_3;
    f32 sp1F0;
    f32 sp1EC;
    s32 sp1E8;
    s32 sp1E4;
    f32 sp1E0;
    s32 sp1DC;
    s32 sp1D8;
    f32 sp1D4;
    s32 sp1D0;
    s32 sp1CC;
    f32 sp1C8;
    f32 sp1C4;
    f32 sp1C0;
    f32 sp1BC;
    s32 sp1B8;
    s32 sp1B4;
    s32 sp1B0;
    f32 sp1A4;
    f32 sp198;
    f32 sp18C;
    f32 sp180;
    f32 sp174;
    f32 sp168;
    f32 sp15C;
    M2C_UNK sp150;
    M2C_UNK sp144;
    M2C_UNK sp138;
    f32 sp12C;
    f32 sp120;
    f32 sp114;
    f32 sp108;
    f32 spFC;
    M2C_UNK spF0;
    M2C_UNK spE4;
    f32 spD8;
    f32 spCC;
    M2C_UNK spC0;
    M2C_UNK spB4;
    f32 spA8;
    f32 sp9C;
    M2C_UNK sp90;
    M2C_UNK sp84;
    f32 sp78;
    M2C_UNK sp6C;
    M2C_UNK sp60;
    f32 sp54;
    M2C_UNK sp48;
    M2C_UNK sp3C;
    f32 sp30;
    f32 sp24;
    s32 sp18;
    f32 spC;
    f32 sp8;
    f32 *temp_r27;
    f32 *temp_r3_15;
    f32 *var_r27_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f13;
    f32 temp_f13_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f24_3;
    f32 temp_f24_4;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f8;
    f32 var_f1;
    f32 var_f25;
    f32 var_f29;
    f32 var_f2;
    f32 var_f31;
    f32 var_f4;
    f64 temp_f2;
    s16 temp_r3_5;
    s32 temp_cr0_eq;
extern u8 temp_r28[];
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r3_6;
    s32 temp_r4_6;
    s32 temp_r7;
    s32 var_r26;
    s32 var_r26_2;
    s32 var_r27_3;
    s32 var_r29;
    s32 var_r30_2;
    u16 temp_r27_2;
    u32 temp_r30_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0;
    u32 var_r0_10;
    u32 var_r0_2;
    u32 var_r0_3;
    u32 var_r0_7;
    u32 var_r0_8;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_10;
    u8 temp_r0_11;
    u8 temp_r0_12;
    u8 temp_r0_13;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r3_10;
    u8 temp_r3_11;
    u8 temp_r3_12;
    u8 temp_r3_14;
    u8 temp_r3_7;
    u8 temp_r3_8;
    f32 sp1F4;
    u8 temp_r5_2;
    u8 temp_r5_4;
    u8 var_r0_4;
    u8 var_r0_5;
    u8 var_r0_6;
    u8 var_r3_2;
    u8 var_r4;
    u8 var_r4_5;
    void **var_r4_2;
    void **var_r4_3;
    void *temp_r27_3;
    void *temp_r29;
    void *temp_r29_2;
    void *temp_r3_13;
    void *temp_r3_16;
    void *temp_r3_2;
    void *temp_r3_4;
    void *temp_r3_9;
    void *temp_r4;
    void *temp_r4_10;
    void *temp_r4_2;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_7;
    void *temp_r4_8;
    void *temp_r4_9;
    void *temp_r5;
    void *temp_r5_3;
    void *temp_r6;
    void *temp_r7_2;
    void *var_r0_9;
    void *var_r27;
    u8 *var_r30;
    void *var_r4_4;

    u32 sp19C;
    u32 sp1A0;
    u32 sp190;
    u32 sp194;
    u32 sp184;
    u32 sp188;
    u32 sp130;
    u32 sp134;
    u32 sp124;
    u32 sp128;
    u32 sp118;
    var_f1 = lbl_803894F0;
    if (var_f1 == farg0) {
        return 1U;
    }
    if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x71) == 4) {
        temp_f0 = M2C_FIELD(lbl_803861E0, f32 *, 0x68);
        if (!(((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1EU) & 1)) {

        } else {
            temp_f1 = M2C_FIELD(arg0, f32 *, 0);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (temp_f1 == temp_f0) {
                var_f1 = lbl_803894F4;
            } else {
                var_f1 = temp_f1 / temp_f0;
            }
        }
        fn_800D9760(var_f1, M2C_FIELD(lbl_803861E0, f32 *, 0x80), farg2, farg3, farg4);
        sp1EC = sp1A4;
        sp1F0 = sp1A8;
        sp1F4 = sp1AC;
    }
    var_f31 = lbl_803894F0;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + farg0);
    temp_f0_2 = M2C_FIELD(lbl_803861E0, f32 *, 0x68);
    if (!(((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1EU) & 1)) {

    } else {
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0);
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f1_2 == temp_f0_2) {
            var_f31 = lbl_803894F4;
        } else {
            var_f31 = temp_f1_2 / temp_f0_2;
        }
    }
    temp_r28 = arg0 + 8;
    temp_r5 = M2C_FIELD(arg0, void **, 8);
    temp_r4 = (void *)(temp_r28 + M2C_FIELD(temp_r5, u8 *, 0xA));
    sp1E0 = M2C_FIELD(temp_r4, f32 *, 0);
    sp1E4 = M2C_FIELD(temp_r4, s32 *, 4);
    sp1E8 = M2C_FIELD(temp_r4, s32 *, 8);
    temp_r4_2 = (void *)(temp_r28 + M2C_FIELD(temp_r5, u8 *, 8));
    sp1D4 = M2C_FIELD(temp_r4_2, f32 *, 0);
    sp1D8 = M2C_FIELD(temp_r4_2, s32 *, 4);
    sp1DC = M2C_FIELD(temp_r4_2, s32 *, 8);
    temp_r0 = M2C_FIELD(lbl_803861DC, u8 *, 0x50);
    if (temp_r0 != 0) {
        temp_r5_2 = M2C_FIELD(arg0, u8 *, 4);
        temp_r29 = (void *)(arg0 + temp_r0);
        if (temp_r5_2 & 2) {
            temp_r4_3 = M2C_FIELD(lbl_803861DC, u8 *, 0x47);
            temp_cr0_eq = temp_r4_3 == 0;
            if (temp_cr0_eq == 0) {
                if (temp_cr0_eq == 0) {
                    var_r30 = M2C_FIELD(lbl_803861DC, void **, 0x4C);
                } else {
                    var_r30 = (unsigned char *)(lbl_803861E4 + 0xCC);
                }
                temp_r3 = temp_r4_3 - 2;
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (var_f31 == lbl_803894F4) {
                    temp_r3_2 = var_r30 + (temp_r3 * 0xC);
                    temp_r4_4 = (void *)(temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0xA));
                    M2C_FIELD(temp_r4_4, f32 *, 0) = (f32) M2C_FIELD(temp_r3_2, f32 *, -0x18);
                    M2C_FIELD(temp_r4_4, f32 *, 4) = (f32) M2C_FIELD(temp_r3_2, f32 *, -0x14);
                    M2C_FIELD(temp_r4_4, f32 *, 8) = (f32) M2C_FIELD(temp_r3_2, f32 *, -0x10);
                } else {
                    temp_r3_3 = temp_r3 - 1;
                    temp_f30 = (var_f31 * (f32) temp_r3_3) + lbl_803894F4;
                    temp_r6 = (void *)(temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0xA));
                    temp_r7 = (s32) (f32) M2C_BITWISE(f64, fn_801FF69C(temp_r3_3 ^ 0x80000000, (u32) temp_r4_3, (u32) temp_r5_2, (u32) lbl_803861DC, (u32) lbl_803861E0, temp_f30));
                    temp_r7_2 = var_r30 + (temp_r7 * 0xC);
                    temp_f30_2 = temp_f30 - (f32) temp_r7;
                    temp_r4_5 = var_r30 + ((temp_r7 - 1) * 0xC);
                    temp_f8 = temp_f30_2 - lbl_803894F4;
                    temp_r3_4 = var_r30 + ((temp_r7 + 1) * 0xC);
                    temp_f13 = lbl_803894F4 + temp_f30_2;
                    temp_f26 = temp_f30_2 - lbl_80389534;
                    temp_r5_3 = var_r30 + ((temp_r7 + 2) * 0xC);
                    temp_f25 = (temp_f26 * (-temp_f30_2 * temp_f8)) / lbl_80389540;
                    temp_f24 = temp_f26 * (temp_f13 * temp_f8) * lbl_8038952C;
                    temp_f0_3 = (temp_f8 * (temp_f13 * temp_f30_2)) / lbl_80389540;
                    temp_f13_2 = temp_f26 * (-temp_f13 * temp_f30_2) * lbl_8038952C;
                    M2C_FIELD(temp_r6, f32 *, 0) = (f32) ((M2C_FIELD(temp_r5_3, f32 *, 0) * temp_f0_3) + ((M2C_FIELD(temp_r3_4, f32 *, 0) * temp_f13_2) + ((M2C_FIELD(temp_r4_5, f32 *, 0) * temp_f25) + (M2C_FIELD(temp_r7_2, f32 *, 0) * temp_f24))));
                    M2C_FIELD(temp_r6, f32 *, 4) = (f32) ((M2C_FIELD(temp_r5_3, f32 *, 4) * temp_f0_3) + ((M2C_FIELD(temp_r3_4, f32 *, 4) * temp_f13_2) + ((M2C_FIELD(temp_r4_5, f32 *, 4) * temp_f25) + (M2C_FIELD(temp_r7_2, f32 *, 4) * temp_f24))));
                    M2C_FIELD(temp_r6, f32 *, 8) = (f32) ((M2C_FIELD(temp_r5_3, f32 *, 8) * temp_f0_3) + ((M2C_FIELD(temp_r3_4, f32 *, 8) * temp_f13_2) + ((M2C_FIELD(temp_r4_5, f32 *, 8) * temp_f25) + (M2C_FIELD(temp_r7_2, f32 *, 8) * temp_f24))));
                }
                fn_800DFB3C(arg0);
                fn_800E16E0(&sp198, temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8), &sp1D4);
                M2C_FIELD(temp_r29, f32 *, 0) = sp198;
                M2C_FIELD(temp_r29, f32 *, 4) = sp19C;
                M2C_FIELD(temp_r29, f32 *, 8) = sp1A0;
                M2C_FIELD(temp_r29, f32 *, 0) = (f32) ((f64) M2C_FIELD(temp_r29, f32 *, 0) / (f64) farg0);
                M2C_FIELD(temp_r29, f32 *, 4) = (f32) ((f64) M2C_FIELD(temp_r29, f32 *, 4) / (f64) farg0);
                M2C_FIELD(temp_r29, f32 *, 8) = (f32) ((f64) M2C_FIELD(temp_r29, f32 *, 8) / (f64) farg0);
            } else {
                temp_r3_5 = M2C_FIELD(lbl_803861D8, s16 *, 0x156);
                if (temp_r3_5 >= 0) {
                    temp_r30 = (s32) (f32) temp_r3_5;
                    if (fn_80108E34((u32) temp_r30) != -1) {
                        temp_r3_6 = fn_80108DA4((u32) temp_r30);
                        temp_f24_2 = M2C_BITWISE(f32, fn_800E15B0((u32) &sp8, temp_r3_6 ^ 0x80000000, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), var_f31 * (f32) temp_r3_6, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)));
                        temp_r4_6 = (s32) sp8;
                        if (temp_r4_6 < temp_r3_6) {
                            fn_80108CD8((u32) (float *) temp_r30, (u32) temp_r4_6);
                            fn_800FA944(temp_f24_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        }
                    }
                    fn_800DFB3C(arg0);
                    fn_800E16E0(&sp18C, temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8), &sp1D4);
                    M2C_FIELD(temp_r29, f32 *, 0) = (float) (sp18C);
                    M2C_FIELD(temp_r29, f32 *, 4) = (float) (sp190);
                    M2C_FIELD(temp_r29, f32 *, 8) = (float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((void *) ((float) ((float) ((float) ((void *) (sp194))))))))))))));
                    M2C_FIELD(temp_r29, f32 *, 0) = (void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((f32) ((f64) M2C_FIELD(temp_r29, f32 *, 0) / (f64) farg0)))))))))))));
                    M2C_FIELD(temp_r29, f32 *, 4) = (void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((f32) ((f64) M2C_FIELD(temp_r29, f32 *, 4) / (f64) farg0)))))))))));
                    M2C_FIELD(temp_r29, f32 *, 8) = (void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((f32) ((f64) M2C_FIELD(temp_r29, f32 *, 8) / (f64) farg0))))))))))))));
                } else if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x85) != 0) {
                    if ((void *) temp_r4_3 != 0) {
                        var_r27 = M2C_FIELD(lbl_803861DC, void **, 0x4C);
                    } else {
                        var_r27 = (void *) (lbl_803861E4 + 0xCC);
                    }
                    temp_r0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
                    if (temp_r0_2 != 0) {
                        var_r0 = M2C_FIELD(temp_r28 + temp_r0_2, M2C_UNK *, 0);
                    } else {
                        var_r0 = 0U;
                    }
                    if (var_r0 == 0U) {
                        M2C_FIELD(var_r27, f32 *, 0) = (f32) (M2C_FIELD(var_r27, f32 *, 0) + M2C_FIELD(&lbl_802D28CC, f32 *, 0));
                        M2C_FIELD(var_r27, f32 *, 4) = (f32) (M2C_FIELD(var_r27, f32 *, 4) + M2C_FIELD(&lbl_802D28CC, f32 *, 4));
                        M2C_FIELD(var_r27, f32 *, 8) = (f32) (M2C_FIELD(var_r27, f32 *, 8) + M2C_FIELD(&lbl_802D28CC, f32 *, 8));
                        M2C_FIELD(var_r27, f32 *, 0xC) = (f32) (M2C_FIELD(var_r27, f32 *, 0xC) + M2C_FIELD(&lbl_802D28CC, f32 *, 0));
                        M2C_FIELD(var_r27, f32 *, 0x10) = (f32) (M2C_FIELD(var_r27, f32 *, 0x10) + M2C_FIELD(&lbl_802D28CC, f32 *, 4));
                        M2C_FIELD(var_r27, f32 *, 0x14) = (f32) (M2C_FIELD(var_r27, f32 *, 0x14) + M2C_FIELD(&lbl_802D28CC, f32 *, 8));
                        M2C_FIELD(var_r27, f32 *, 0x18) = (f32) (M2C_FIELD(var_r27, f32 *, 0x18) + M2C_FIELD(&lbl_802D28CC, f32 *, 0));
                        M2C_FIELD(var_r27, f32 *, 0x1C) = (f32) (M2C_FIELD(var_r27, f32 *, 0x1C) + M2C_FIELD(&lbl_802D28CC, f32 *, 4));
                        M2C_FIELD(var_r27, f32 *, 0x20) = (f32) (M2C_FIELD(var_r27, f32 *, 0x20) + M2C_FIELD(&lbl_802D28CC, f32 *, 8));
                        M2C_FIELD(var_r27, f32 *, 0x24) = (f32) (M2C_FIELD(var_r27, f32 *, 0x24) + M2C_FIELD(&lbl_802D28CC, f32 *, 0));
                        M2C_FIELD(var_r27, f32 *, 0x28) = (f32) (M2C_FIELD(var_r27, f32 *, 0x28) + M2C_FIELD(&lbl_802D28CC, f32 *, 4));
                        M2C_FIELD(var_r27, f32 *, 0x2C) = (f32) (M2C_FIELD(var_r27, f32 *, 0x2C) + M2C_FIELD(&lbl_802D28CC, f32 *, 8));
                    }
                    temp_f24_3 = lbl_803894F4 - var_f31;
                    fn_800E1588(var_f31 * (var_f31 * var_f31));
                    temp_f26_2 = lbl_8038953C * temp_f24_3;
                    fn_800E1588(var_f31 * (temp_f26_2 * var_f31));
                    fn_800E1588(var_f31 * (temp_f26_2 * temp_f24_3));
                    fn_800E1588(temp_f24_3 * (temp_f24_3 * temp_f24_3));
                    fn_800E1554(&sp168, &sp15C, &(void *) sp150);
                    fn_800E1554(&sp174, &sp168, &sp144);
                    fn_800E1554(&sp180, &sp174, &sp138);
                    temp_r4_7 = (float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((void *) (temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0xA))))))))))))));
                    M2C_FIELD(temp_r4_7, f32 *, 0) = (float) (sp180);
                    M2C_FIELD(temp_r4_7, f32 *, 4) = (float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float) ((float *) (sp184)))))))))))));
                    M2C_FIELD(temp_r4_7, f32 *, 8) = sp188;
                    fn_800DFB3C(arg0);
                    fn_800E16E0(&sp12C, (float *) temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8), &sp1D4);
                    M2C_FIELD(temp_r29, f32 *, 0) = sp12C;
                    M2C_FIELD(temp_r29, f32 *, 4) = sp130;
                    M2C_FIELD(temp_r29, f32 *, 8) = sp134;
                    M2C_FIELD(temp_r29, f32 *, 0) = (f32) ((f64) M2C_FIELD(temp_r29, f32 *, 0) / (f64) farg0);
                    M2C_FIELD(temp_r29, f32 *, 4) = (f32) ((f64) M2C_FIELD(temp_r29, f32 *, 4) / (f64) farg0);
                    M2C_FIELD(temp_r29, f32 *, 8) = (f32) ((f64) M2C_FIELD(temp_r29, f32 *, 8) / (f64) farg0);
                } else {
                    if (!(temp_r5_2 & 8)) {
                        temp_r0_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
                        if (temp_r0_3 != 0) {
                            var_r0_2 = *(temp_r28 + temp_r0_3);
                        } else {
                            var_r0_2 = 0U;
                        }
                        if (var_r0_2 == 0U) {
                            temp_r4_8 = temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0xA);
                            M2C_FIELD(temp_r4_8, f32 *, 0) = (f32) (M2C_FIELD(temp_r4_8, f32 *, 0) + M2C_FIELD(&lbl_802D28CC, f32 *, 0));
                            M2C_FIELD(temp_r4_8, f32 *, 4) = (f32) (M2C_FIELD(temp_r4_8, f32 *, 4) + M2C_FIELD(&lbl_802D28CC, f32 *, 4));
                            M2C_FIELD(temp_r4_8, f32 *, 8) = (f32) (M2C_FIELD(temp_r4_8, f32 *, 8) + M2C_FIELD(&lbl_802D28CC, f32 *, 8));
                        }
                    }
                    fn_800E1588(farg0);
                    M2C_FIELD(temp_r29, f32 *, 0) = (f32) (M2C_FIELD(temp_r29, f32 *, 0) + sp120);
                    M2C_FIELD(temp_r29, f32 *, 4) = (f32) (M2C_FIELD(temp_r29, f32 *, 4) + sp124);
                    M2C_FIELD(temp_r29, f32 *, 8) = (f32) (M2C_FIELD(temp_r29, f32 *, 8) + sp128);
                    temp_r0_4 = M2C_FIELD(lbl_803861DC, u8 *, 0x51);
                    if (temp_r0_4 != 0) {
                        temp_f1_3 = *((u8 *) (arg0) + temp_r0_4);
                        M2C_FIELD(temp_r29, f32 *, 0) = (f32) ((f64) M2C_FIELD(temp_r29, f32 *, 0) * (f64) temp_f1_3);
                        M2C_FIELD(temp_r29, f32 *, 4) = (f32) ((f64) M2C_FIELD(temp_r29, f32 *, 4) * (f64) temp_f1_3);
                        M2C_FIELD(temp_r29, f32 *, 8) = (f32) ((f64) M2C_FIELD(temp_r29, f32 *, 8) * (f64) temp_f1_3);
                    }
                    temp_f1_4 = M2C_FIELD(lbl_803861E0, f32 *, 0x7C);
                    if (temp_f1_4 != lbl_803894F0) {
                        temp_r0_5 = M2C_FIELD(lbl_803861DC, u8 *, 0x53);
                        if (temp_r0_5 != 0) {
                            var_f2 = *((u8 *) (arg0) + temp_r0_5);
                        } else {
                            var_f2 = M2C_FIELD(lbl_803861D8, f32 *, 0xE8);
                        }
                        M2C_FIELD(temp_r29, f32 *, 4) = (f32) -((temp_f1_4 * farg0 * var_f2) - M2C_FIELD(temp_r29, f32 *, 4));
                    }
                    fn_800E1588(farg0);
                    temp_r4_9 = temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0xA);
                    M2C_FIELD(temp_r4_9, f32 *, 0) = (f32) (M2C_FIELD(temp_r4_9, f32 *, 0) + sp114);
                    M2C_FIELD(temp_r4_9, f32 *, 4) = (f32) (M2C_FIELD(temp_r4_9, f32 *, 4) + sp118);
                    M2C_FIELD(temp_r4_9, f32 *, 8) = (f32) (M2C_FIELD(temp_r4_9, f32 *, 8) + sp11C);
                    fn_800DFB3C(arg0);
                }
            }
        } else {
            temp_r0_6 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
            if (temp_r0_6 != 0) {
                var_r0_3 = *(temp_r28 + temp_r0_6);
            } else {
                var_r0_3 = 0U;
            }
            if (var_r0_3 == 0U) {
                temp_r4_10 = temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0xA);
                M2C_FIELD(temp_r4_10, f32 *, 0) = (f32) (M2C_FIELD(temp_r4_10, f32 *, 0) + M2C_FIELD(&lbl_802D28CC, f32 *, 0));
                M2C_FIELD(temp_r4_10, f32 *, 4) = (f32) (M2C_FIELD(temp_r4_10, f32 *, 4) + M2C_FIELD(&lbl_802D28CC, f32 *, 4));
                M2C_FIELD(temp_r4_10, f32 *, 8) = (f32) (M2C_FIELD(temp_r4_10, f32 *, 8) + M2C_FIELD(&lbl_802D28CC, f32 *, 8));
            }
            fn_800DFB3C(arg0);
        }
    }
    fn_800D3D44(lbl_803861D8, temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8));
    var_r30_2 = 0;
    var_r0_4 = 0;
    temp_r5_4 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
    if ((temp_r5_4 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
        var_r0_4 = 1;
    }
    if (var_r0_4 != 0) {
        temp_r29_2 = arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x55);
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x71) == 4) {
            fn_800D9760(var_f31, M2C_FIELD(lbl_803861E0, f32 *, 0x80), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            sp1C8 = sp108;
            sp1CC = sp10C;
            sp1D0 = sp110;
            temp_f24_4 = M2C_FIELD(lbl_803861E0, f32 *, 0x6C) / (f32) M2C_FIELD(lbl_803861E0, u8 *, 0x70);
            var_f25 = (lbl_803894F4 - M2C_FIELD(temp_r29_2, f32 *, 0)) * temp_f24_4;
loop_77:
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (var_f25 == farg0) {
                if ((u8) M2C_FIELD(temp_r29_2, u8 *, 0xA) != 0) {
                    M2C_FIELD(temp_r29_2, u8 *, 9) = (u8) (M2C_FIELD(temp_r29_2, u8 *, 9) + 1);
                    M2C_FIELD(temp_r29_2, u8 *, 0xA) = (u8) (M2C_FIELD(temp_r29_2, u8 *, 0xA) - 1);
                }
                if (!(M2C_FIELD(arg0, u8 *, 4) & 4)) {
                    temp_r3_7 = M2C_FIELD(temp_r29_2, u8 *, 9);
                    if (temp_r3_7 != 0) {
                        M2C_FIELD(temp_r29_2, u8 *, 9) = (u8) (temp_r3_7 - 1);
                    }
                }
                if (M2C_FIELD(arg0, u8 *, 4) & 4) {
                    temp_r3_8 = M2C_FIELD(temp_r29_2, u8 *, 8);
                    if (temp_r3_8 != 0) {
                        var_r0_5 = temp_r3_8 - 1;
                    } else {
                        var_r0_5 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
                    }
                    M2C_FIELD(temp_r29_2, u8 *, 8) = var_r0_5;
                    fn_800E16E0(&spD8, &sp1C8, &sp1EC);
                    fn_800E152C(farg0);
                    fn_800E1588(var_f25);
                    fn_800E1554(&spFC, &sp1EC, &spF0);
                    temp_r3_9 = fn_800E1470(arg0, 0U);
                    M2C_FIELD(temp_r3_9, f32 *, 0) = spFC;
                    M2C_FIELD(temp_r3_9, f32 *, 4) = sp100;
                    M2C_FIELD(temp_r3_9, f32 *, 8) = sp104;
                    temp_r3_10 = M2C_FIELD(arg0, u8 *, 4);
                    if (!(temp_r3_10 & 2)) {
                        M2C_FIELD(arg0, u8 *, 4) = (u8) (temp_r3_10 & 0xFFFFFFFB);
                    }
                }
                var_f25 += temp_f24_4;
                var_r30_2 += 1;
                goto loop_77;
            }
            M2C_FIELD(temp_r29_2, f32 *, 0) = (f32) ((temp_f24_4 - (var_f25 - farg0)) / temp_f24_4);
            if (M2C_FIELD(arg0, u8 *, 4) & 2) {
                M2C_FIELD(temp_r29_2, f32 *, 4) = (f32) M2C_FIELD(temp_r29_2, f32 *, 0);
            }
        } else {
            temp_f30_3 = M2C_FIELD(lbl_803861E0, f32 *, 0x6C) / (f32) temp_r5_4;
            var_f29 = (lbl_803894F4 - M2C_FIELD(temp_r29_2, f32 *, 0)) * temp_f30_3;
loop_129:
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (var_f29 == farg0) {
                if ((u8) M2C_FIELD(temp_r29_2, u8 *, 0xA) != 0) {
                    M2C_FIELD(temp_r29_2, u8 *, 9) = (u8) (M2C_FIELD(temp_r29_2, u8 *, 9) + 1);
                    M2C_FIELD(temp_r29_2, u8 *, 0xA) = (u8) (M2C_FIELD(temp_r29_2, u8 *, 0xA) - 1);
                }
                if (!(M2C_FIELD(arg0, u8 *, 4) & 4)) {
                    temp_r3_11 = M2C_FIELD(temp_r29_2, u8 *, 9);
                    if (temp_r3_11 != 0) {
                        M2C_FIELD(temp_r29_2, u8 *, 9) = (u8) (temp_r3_11 - 1);
                    }
                }
                if (M2C_FIELD(arg0, u8 *, 4) & 4) {
                    temp_r3_12 = M2C_FIELD(temp_r29_2, u8 *, 8);
                    if (temp_r3_12 != 0) {
                        var_r0_6 = temp_r3_12 - 1;
                    } else {
                        var_r0_6 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
                    }
                    M2C_FIELD(temp_r29_2, u8 *, 8) = var_r0_6;
                    var_r4 = 0;
                    if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x77) == 2) {
                        temp_r0_7 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
                        if (temp_r0_7 != 0) {
                            var_r0_7 = *(temp_r28 + temp_r0_7);
                        } else {
                            var_r0_7 = 0U;
                        }
                        if (var_r0_7 != 0U) {
                            var_r4 = 1;
                        }
                    }
                    if (var_r4 != 0) {
                        fn_800E16E0(&spCC, temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 0xA), &sp1E0);
                        fn_800E152C(farg0);
                        fn_800E1588(var_f29);
                        fn_800E1554(&spA8, &sp1E0, &spB4);
                        var_r27_2 = &spA8;
                    } else if (M2C_FIELD(arg0, u8 *, 4) & 8) {
                        fn_800E16E0(&sp9C, temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8), &sp1D4);
                        fn_800E152C(farg0);
                        fn_800E1588(var_f29);
                        fn_800E1554(&sp78, &sp1D4, &sp84);
                        var_r27_2 = &sp78;
                    } else {
                        temp_r27 = temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8);
                        fn_800E1588(farg0 - var_f29);
                        fn_800E152C(farg0);
                        fn_800E16E0(&sp54, temp_r27, &sp1D4);
                        fn_800E152C(farg0);
                        fn_800E1588(var_f29);
                        fn_800E1554(&sp30, &sp1D4, &sp3C);
                        fn_800E1554(&sp24, &sp30, &sp60);
                        var_r27_2 = &sp24;
                    }
                    temp_r3_13 = fn_800E1470(arg0, 0U);
                    M2C_FIELD(temp_r3_13, f32 *, 0) = (f32) M2C_FIELD(var_r27_2, f32 *, 0);
                    M2C_FIELD(temp_r3_13, f32 *, 4) = (f32) M2C_FIELD(var_r27_2, f32 *, 4);
                    M2C_FIELD(temp_r3_13, f32 *, 8) = (f32) M2C_FIELD(var_r27_2, f32 *, 8);
                    if (M2C_FIELD(lbl_803861D8, u8 *, 0x47) & 0x10) {
                        temp_r0_8 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
                        if (temp_r0_8 != 0) {
                            var_r0_8 = *(temp_r28 + temp_r0_8);
                        } else {
                            var_r0_8 = 0U;
                        }
                        if (var_r0_8 != 0U) {
                            temp_r0_9 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
                            if (temp_r0_9 != 0) {
                                var_r4_2 = *(temp_r28 + temp_r0_9);
                            } else {
                                var_r4_2 = NULL;
                            }
                            temp_r0_10 = M2C_FIELD(*var_r4_2, u8 *, 7);
                            if (temp_r0_10 != 0) {
                                var_r0_9 = var_r4_2 + temp_r0_10;
                            } else {
                                var_r0_9 = NULL;
                            }
                            if (var_r0_9 != NULL) {
                                temp_r0_11 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
                                if (temp_r0_11 != 0) {
                                    var_r4_3 = *(temp_r28 + temp_r0_11);
                                } else {
                                    var_r4_3 = NULL;
                                }
                                temp_r0_12 = M2C_FIELD(*var_r4_3, u8 *, 7);
                                if (temp_r0_12 != 0) {
                                    var_r4_4 = var_r4_3 + temp_r0_12;
                                } else {
                                    var_r4_4 = NULL;
                                }
                                sp1C0 = M2C_FIELD(var_r4_4, f32 *, 0x10);
                                sp1C4 = M2C_FIELD(var_r4_4, f32 *, 0x14);
                                temp_f2 = fabs(sp1C0);
                                sp1BC = M2C_FIELD(var_r4_4, f32 *, 0xC);
                                temp_f1_5 = (f32) temp_f2;
                                var_f4 = (f32) fabs(sp1C4);
                                if (temp_f1_5 < var_f4) {

                                } else {
                                    var_f4 = temp_f1_5;
                                }
                                temp_f0_4 = (f32) fabs(sp1BC);
                                if (temp_f0_4 < var_f4) {

                                } else {
                                    var_f4 = temp_f0_4;
                                }
                                temp_r27_2 = (((((u32) (s32) ((lbl_80389544 * sp1BC) / var_f4) >> 0xBU) & 0x1F & ~0x3E0) | (((u32) (s32) ((lbl_80389544 * sp1C0) / var_f4) >> 6U) & 0x3E0)) & ~0x7C00) | (((u32) (s32) ((lbl_80389544 * sp1C4) / var_f4) >> 1U) & 0x7C00);
                                *fn_800E13B0(arg0, 0U) = temp_r27_2;
                            }
                        }
                    }
                    temp_r3_14 = M2C_FIELD(arg0, u8 *, 4);
                    if (!(temp_r3_14 & 2)) {
                        M2C_FIELD(arg0, u8 *, 4) = (u8) (temp_r3_14 & 0xFFFFFFFB);
                    }
                }
                var_f29 += temp_f30_3;
                var_r30_2 += 1;
                goto loop_129;
            }
            M2C_FIELD(temp_r29_2, f32 *, 0) = (f32) ((temp_f30_3 - (var_f29 - farg0)) / temp_f30_3);
            if (M2C_FIELD(arg0, u8 *, 4) & 2) {
                M2C_FIELD(temp_r29_2, f32 *, 4) = (f32) M2C_FIELD(temp_r29_2, f32 *, 0);
            }
            if (!(M2C_FIELD(arg0, u8 *, 4) & 8)) {
                var_r4_5 = 0;
                if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x77) == 2) {
                    temp_r0_13 = M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 4);
                    if (temp_r0_13 != 0) {
                        var_r0_10 = *(temp_r28 + temp_r0_13);
                    } else {
                        var_r0_10 = 0U;
                    }
                    if (var_r0_10 != 0U) {
                        var_r4_5 = 1;
                    }
                }
                if (var_r4_5 == 0) {
                    var_r26 = var_r30_2;
loop_142:
                    if (var_r26 < (s32) (M2C_FIELD(lbl_803861E0, u8 *, 0x70) + 1)) {
                        temp_r3_15 = fn_800E1470(arg0, (u32) var_r26);
                        temp_f1_6 = M2C_FIELD(temp_r3_15, f32 *, 0);
                        var_r26 += 1;
                        M2C_FIELD(temp_r3_15, f32 *, 0) = temp_f1_6 + M2C_FIELD(&lbl_802D28CC, f32 *, 0);
                        M2C_FIELD(temp_r3_15, f32 *, 4) = (f32) (M2C_FIELD(temp_r3_15, f32 *, 4) + M2C_FIELD(&lbl_802D28CC, f32 *, 4));
                        M2C_FIELD(temp_r3_15, f32 *, 8) = (f32) (M2C_FIELD(temp_r3_15, f32 *, 8) + M2C_FIELD(&lbl_802D28CC, f32 *, 8));
                        goto loop_142;
                    }
                }
            }
            var_r26_2 = 0;
loop_145:
            if (var_r26_2 < (s32) M2C_FIELD(temp_r29_2, u8 *, 9)) {
                fn_800D9AA4((u32) &sp18, arg0, (u32) var_r26_2, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                sp1B0 = sp18;
                sp1B4 = sp1C;
                sp1B8 = sp20;
                fn_800D3D44(lbl_803861D8, &sp1B0);
                var_r26_2 += 1;
                goto loop_145;
            }
        }
    }
    if (M2C_FIELD(lbl_803861DC, s32 *, 0x1C) & 1) {
        temp_r27_3 = arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x52);
        temp_ret = fn_800E1354(var_f31, M2C_FIELD(lbl_803861E0, f32 *, 0x80), M2C_ERROR(/* Read from unset register $f3 */));
        temp_f1_7 = lbl_80389520 * M2C_BITWISE(f32, temp_ret);
        M2C_FIELD(temp_r27_3, s16 *, 2) = (s16) (temp_f1_7 / lbl_80389524);
        if ((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x73) != 2) {
            temp_ret_2 = fn_8015F068(M2C_FIELD(temp_r27_3, s16 *, 0) + M2C_FIELD(temp_r27_3, s16 *, 2), (u32) (u64) temp_ret, temp_f1_7);
            temp_f1_8 = M2C_BITWISE(f32, temp_ret_2);
            M2C_FIELD(temp_r27_3, f32 *, 4) = temp_f1_8;
            M2C_FIELD(temp_r27_3, f32 *, 8) = M2C_BITWISE(f32, fn_8015EFD0(M2C_FIELD(temp_r27_3, s16 *, 0) + M2C_FIELD(temp_r27_3, s16 *, 2), (u32) (u64) temp_ret_2, temp_f1_8));
        }
    }
    var_r29 = 1;
    if (var_r30_2 != 0) {
        var_r29 = var_r30_2;
    }
    var_r27_3 = 0;
loop_155:
    if (var_r27_3 < var_r29) {
        temp_r30_2 = fn_800E1260(arg0, (u32) var_r27_3);
        M2C_FIELD(temp_r30_2, u8 *, 0) = fn_800E1184(var_f31, M2C_FIELD(lbl_803861E0, f32 *, 0x80), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        M2C_FIELD(temp_r30_2, u8 *, 1) = fn_800E1184(var_f31, M2C_FIELD(lbl_803861E0, f32 *, 0x80), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        M2C_FIELD(temp_r30_2, u8 *, 2) = fn_800E1184(var_f31, M2C_FIELD(lbl_803861E0, f32 *, 0x80), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        M2C_FIELD(temp_r30_2, u8 *, 3) = fn_800E1184(var_f31, M2C_FIELD(lbl_803861E0, f32 *, 0x80), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        if ((u32) (M2C_FIELD(lbl_803861DC, s32 *, 8) + 0x10000) != -1U) {
            M2C_FIELD(temp_r30_2, u8 *, 0) = (u8) ((s32) (M2C_FIELD(temp_r30_2, u8 *, 0) * (u8) M2C_FIELD(lbl_803861DC, s32 *, 8)) >> 8);
            M2C_FIELD(temp_r30_2, u8 *, 1) = (u8) ((s32) (M2C_FIELD(temp_r30_2, u8 *, 1) * M2C_FIELD(lbl_803861DC, u8 *, 9)) >> 8);
            M2C_FIELD(temp_r30_2, u8 *, 2) = (u8) ((s32) (M2C_FIELD(temp_r30_2, u8 *, 2) * M2C_FIELD(lbl_803861DC, u8 *, 0xA)) >> 8);
            M2C_FIELD(temp_r30_2, u8 *, 3) = (u8) ((s32) (M2C_FIELD(temp_r30_2, u8 *, 3) * M2C_FIELD(lbl_803861DC, u8 *, 0xB)) >> 8);
        }
        var_r27_3 += 1;
        goto loop_155;
    }
    if (((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU) != 0) {
        var_r3 = fn_800D38E4(lbl_803861D8);
    } else {
        var_r3 = ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1EU) & 1;
    }
    if (var_r3 != 0) {
        var_r3_2 = 0;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) & 0xFFFFFFFD);
        if (((u8) M2C_FIELD(lbl_803861E0, u8 *, 0x70) != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
            var_r3_2 = 1;
        }
        if (((var_r3_2 == 0) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((M2C_FIELD(arg0, f32 *, 0) == M2C_FIELD(lbl_803861E0, f32 *, 0x6C)) != 0))) || ((temp_r3_16 = arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x55), (((u8) M2C_FIELD(temp_r3_16, u8 *, 9) == 0) != 0)) && ((u8) M2C_FIELD(temp_r3_16, u8 *, 0xA) == 0))) {
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) & 0xFE);
        }
    }
    if ((u8) M2C_FIELD(lbl_803861DC, u8 *, 0x54) != 0) {
        fn_800E16E0(&spC, &sp1D4, temp_r28 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), u8 *, 8));
        M2C_FIELD(&lbl_802D2918, f32 *, 0) = spC;
        M2C_FIELD(&lbl_802D2918, f32 *, 4) = sp10;
        M2C_FIELD(&lbl_802D2918, f32 *, 8) = sp14;
    }
    return M2C_FIELD(arg0, u8 *, 4) & 1;
}
