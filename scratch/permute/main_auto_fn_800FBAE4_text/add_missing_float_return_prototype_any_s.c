#include "types.h"
extern u32 sp64;
extern u32 sp60;
extern u32 sp18;
extern u32 sp68;

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D7E28;
__declspec(section ".data") extern M2C_UNK lbl_802D7E38;
extern f32 lbl_80385B00;
extern s32 lbl_80385B04;
extern f32 lbl_80385B08;
extern s32 lbl_80385B14;
extern f32 lbl_803862D8;
extern f32 lbl_803862DC;
extern f32 lbl_803862E0;
extern f32 lbl_803862E4;
extern const s32 lbl_80389C50;
extern const f32 lbl_80389C54;
extern f32 lbl_80389C5C;
extern const f32 lbl_80389C64;
extern f32 lbl_80389C68;
extern const f32 lbl_80389C6C;
extern const f32 lbl_80389C74;
extern const f32 lbl_80389C78;
extern f32 lbl_80389C7C;
extern const f32 lbl_80389C80;
extern f32 lbl_80389C84;
extern const f32 lbl_80389C88;
extern const f32 lbl_80389C8C;
extern const f32 lbl_80389C90;
extern const f32 lbl_80389C94;
extern f32 lbl_80389C98;
extern const f32 lbl_80389C9C;
extern f32 lbl_80389CA0;
extern f32 lbl_80389CA4;
extern f32 lbl_80389CA8;
extern const f32 lbl_80389CAC;
extern f32 lbl_80389CB0;
extern const f32 lbl_80389CB4;
extern f32 lbl_80389CB8;
extern const f32 lbl_80389CBC;
extern const f32 lbl_80389CC0;
extern const f32 lbl_80389CC4;
extern f32 lbl_80389CC8;
extern const f32 lbl_80389CCC;
extern f32 lbl_80389CD0;
extern const f32 lbl_80389CD4;
extern const f32 lbl_80389CD8;
extern const f32 lbl_80389CDC;
extern f32 lbl_80389CE0;
extern f32 lbl_80389CE4;
extern const f32 lbl_80389CE8;
extern f32 lbl_80389CEC;
extern const f32 lbl_80389CF0;
extern const f32 lbl_80389CF4;
extern const f32 lbl_80389CF8;
extern f32 lbl_80389CFC;
extern f32 lbl_80389D00;
extern const f32 lbl_80389D04;
extern const f64 lbl_80389D10;

extern M2C_UNK unksp21;
extern M2C_UNK unksp22;
extern M2C_UNK unksp23;
u32 fn_800FBAE4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    s32 sp20;                                       /* compiler-managed */
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    f32 var_f1;
    f32 var_f2;
    f32 var_f30;
    f32 var_f4;
    s16 temp_r6;
    s16 temp_r6_2;
    s32 temp_r0_2;
    s32 temp_r28;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r7;
    s32 temp_r7_2;
    u32 temp_r28_2;
    u32 temp_r31;
    u32 temp_ret;
    u32 var_r3_2;
    u8 temp_r0;
    u8 var_r3;
    void *temp_r30;
    void *temp_r30_2;
    void *temp_r3;
    void *temp_r3_2;

    temp_r7 = lbl_80385B14 * 0x48;
    sp20 = lbl_80389C50;
    temp_r3 = (u8 *)&lbl_802A2B60 + temp_r7;
    temp_r6 = M2C_FIELD(temp_r3, s16 *, 0x1A);
    if (temp_r6 == 0) {
        *((s32 *) &var_f4) = lbl_80389C54;
    } else {
        var_f4 = (f32) M2C_FIELD(temp_r3, s16 *, 0x18) / (f32) temp_r6;
    }
    temp_r3_2 = (u8 *)&lbl_802A2B60 + temp_r7;
    temp_r6_2 = M2C_FIELD(temp_r3_2, s16 *, 0x1E);
    if (temp_r6_2 == 0) {
        var_f2 = lbl_80389C54;
    } else {
        var_f2 = (f32) M2C_FIELD(temp_r3_2, s16 *, 0x1C) / (f32) temp_r6_2;
    }
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) || (var_r3 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x168), ((var_r3 == 0) != 0))) {
        var_r3 = M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10;
        if (var_r3 == 0) {
            temp_r5 = lbl_80385B14 * 0x70;
            var_r3 = M2C_FIELD((arg0 + temp_r5), u8 *, 0xA8);
            if ((var_r3 != 0) && ((s32) lbl_80385B14 < 4)) {
                temp_r30 = (void *)(arg0 + (temp_r5 + 0x40));
                if (!(M2C_FIELD(arg0, f32 *, 0x3C) > lbl_80389C54)) {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
                            var_f4 = var_f2;
                        } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 2) {
                            var_f4 = var_f2;
                        } else if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x18) || ((u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) - 0x19) <= 1U) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1E)) {
                            var_f4 = var_f2;
                        }
                    }
                    temp_f3 = M2C_FIELD(temp_r30, f32 *, 0);
                    if (temp_f3 != var_f4) {
                        if (temp_f3 < var_f4) {
                            M2C_FIELD(temp_r30, f32 *, 0) = (f32) ((lbl_80385B08 * lbl_80389C5C) + temp_f3);
                            var_f0 = M2C_FIELD(temp_r30, f32 *, 0);
                            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                            if (var_f0 == var_f4) {
                                var_f0 = var_f4;
                            }
                            M2C_FIELD(temp_r30, f32 *, 0) = var_f0;
                        } else {
                            M2C_FIELD(temp_r30, f32 *, 0) = (f32) -((lbl_80385B08 * lbl_80389C5C) - temp_f3);
                            var_f0_2 = M2C_FIELD(temp_r30, f32 *, 0);
                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                            if (var_f0_2 == var_f4) {
                                var_f0_2 = var_f4;
                            }
                            M2C_FIELD(temp_r30, f32 *, 0) = var_f0_2;
                        }
                    }
                    temp_f3_2 = M2C_FIELD(temp_r30, f32 *, 4);
                    if (temp_f3_2 != var_f2) {
                        if (temp_f3_2 < var_f2) {
                            M2C_FIELD(temp_r30, f32 *, 4) = (f32) ((lbl_80385B08 * lbl_80389C5C) + temp_f3_2);
                            temp_f0 = M2C_FIELD(temp_r30, f32 *, 4);
                            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                            if (temp_f0 == var_f2) {

                            } else {
                                var_f2 = temp_f0;
                            }
                            M2C_FIELD(temp_r30, f32 *, 4) = var_f2;
                        } else {
                            M2C_FIELD(temp_r30, f32 *, 4) = (f32) -((lbl_80385B08 * lbl_80389C5C) - temp_f3_2);
                            temp_f0_2 = M2C_FIELD(temp_r30, f32 *, 4);
                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                            if (temp_f0_2 == var_f2) {

                            } else {
                                var_f2 = temp_f0_2;
                            }
                            M2C_FIELD(temp_r30, f32 *, 4) = var_f2;
                        }
                    }
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (M2C_FIELD(temp_r30, f32 *, 0) == lbl_80389C74) {
                        sp20 = 0xFF;
                        unksp21 = 0;
                        unksp22 = 0;
                    } else {
                        sp20 = 0;
                        unksp21 = 0xFF;
                        unksp22 = 0;
                    }
                    M2C_FIELD(temp_r30, u8 *, 0x28) = sp20;
                    M2C_FIELD(temp_r30, u8 *, 0x29) = unksp21;
                    M2C_FIELD(temp_r30, u8 *, 0x2A) = unksp22;
                    M2C_FIELD(temp_r30, u8 *, 0x2B) = unksp23;
                    M2C_FIELD(temp_r30, f32 *, 0x40) = (f32) ((f32) M2C_FIELD(temp_r30, u8 *, 0x28) / lbl_80389C78);
                    M2C_FIELD(temp_r30, f32 *, 0x44) = (f32) ((f32) M2C_FIELD(temp_r30, u8 *, 0x29) / lbl_80389C78);
                    M2C_FIELD(temp_r30, f32 *, 0x48) = (f32) ((f32) M2C_FIELD(temp_r30, u8 *, 0x2A) / lbl_80389C78);
                    M2C_FIELD(temp_r30, f32 *, 0x4C) = (f32) ((f32) M2C_FIELD(temp_r30, u8 *, 0x2B) / lbl_80389C78);
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) == 0) {
                        fn_800FC718(arg0, 0U, (u32) unksp22, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D), M2C_FIELD(temp_r30, f32 *, 0), (f32) lbl_80389D10, temp_f3_2, var_f4, farg4, farg5, farg6);
                    }
                    if ((s16) M2C_FIELD(((u8 *)&lbl_802A2B60 + (lbl_80385B14 * 0x48)), s16 *, 0x1C) > 0) {
                        fn_800FC718(arg0, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_FIELD(temp_r30, f32 *, 4), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                    }
                    temp_r28 = lbl_80385B14;
                    temp_f29 = lbl_803862D8;
                    temp_f31 = lbl_803862DC;
                    var_f30 = lbl_80389C54;
                    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2)) {
                        var_f30 = lbl_80389C7C;
                    }
                    temp_r30_2 = (void *) (arg0 + 0x300);
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                        var_r3_2 = fn_801EFB1C(lbl_80389C80 * M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r28 * 0x48)), f32 *, 0x20) * lbl_80389C5C, lbl_80389C80);
                        temp_r7_2 = temp_r28 * 4;
                        M2C_FIELD(arg0, f32 *, 0x300) = (f32) (lbl_80389C84 + (temp_f29 + *((u8 *)&lbl_802D7E28 + temp_r7_2)));
                        M2C_FIELD(temp_r30_2, f32 *, 4) = (f32) (lbl_80389C88 + (temp_f31 + *((u8 *)&lbl_802D7E38 + temp_r7_2)));
                        M2C_FIELD(temp_r30_2, s32 *, 0x44) = 0x10002F70;
                    } else {
                        var_r3_2 = fn_801EFB1C(lbl_80389C8C * M2C_FIELD(((u8 *)&lbl_802A2B60 + (temp_r28 * 0x48)), f32 *, 0x20) * lbl_80389C5C, lbl_80389C8C);
                        M2C_FIELD(arg0, f32 *, 0x300) = (f32) (lbl_80389C90 + temp_f29);
                        M2C_FIELD(temp_r30_2, f32 *, 4) = (f32) (lbl_80389C94 + temp_f31);
                        M2C_FIELD(temp_r30_2, s32 *, 0x44) = 0x10002F63;
                    }
                    M2C_FIELD(temp_r30_2, f32 *, 4) = (f32) (M2C_FIELD(temp_r30_2, f32 *, 4) + var_f30);
                    M2C_FIELD(temp_r30_2, f32 *, 8) = (f32) lbl_80389C6C;
                    M2C_FIELD(temp_r30_2, f32 *, 0x18) = (f32) (lbl_80389C64 * (f32) var_r3_2);
                    M2C_FIELD(temp_r30_2, f32 *, 0x20) = (f32) lbl_80389C98;
                    M2C_FIELD(temp_r30_2, f32 *, 0x24) = (f32) lbl_80389C98;
                    M2C_FIELD(temp_r30_2, s32 *, 0x40) = (s32) (M2C_FIELD(temp_r30_2, s32 *, 0x40) | 0x20000);
                    var_r3 = fn_8016F89C((u32) temp_r30_2);
                    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) && ((s32) M2C_FIELD(arg0, s32 *, 0x214) != 0)) {
                        temp_f2 = M2C_FIELD(arg0, f32 *, 0x208);
                        temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x200);
                        if (temp_f2 != temp_f0_3) {
                            if (temp_f2 < temp_f0_3) {
                                M2C_FIELD(arg0, f32 *, 0x208) = (f32) ((lbl_80385B08 * lbl_80389C5C) + temp_f2);
                                temp_f1 = M2C_FIELD(arg0, f32 *, 0x208);
                                var_f0_3 = M2C_FIELD(arg0, f32 *, 0x200);
                                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                                if (temp_f1 == var_f0_3) {

                                } else {
                                    var_f0_3 = temp_f1;
                                }
                                M2C_FIELD(arg0, f32 *, 0x208) = var_f0_3;
                            } else {
                                M2C_FIELD(arg0, f32 *, 0x208) = (f32) -((lbl_80385B08 * lbl_80389C5C) - temp_f2);
                                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x208);
                                var_f0_4 = M2C_FIELD(arg0, f32 *, 0x200);
                                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                                if (temp_f1_2 == var_f0_4) {

                                } else {
                                    var_f0_4 = temp_f1_2;
                                }
                                M2C_FIELD(arg0, f32 *, 0x208) = var_f0_4;
                            }
                        }
                        temp_f30 = M2C_FIELD(arg0, f32 *, 0x208);
                        if (lbl_80389C54 == M2C_FIELD(arg0, f32 *, 0x200)) {
                            M2C_FIELD(arg0, f32 *, 0x204) = (f32) (M2C_FIELD(arg0, f32 *, 0x204) - lbl_80385B08);
                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                            if (M2C_FIELD(arg0, f32 *, 0x204) == lbl_80389C54) {

                            } else {
                                goto block_68;
                            }
                        } else {
                            M2C_FIELD(arg0, f32 *, 0x204) = (f32) lbl_80389C64;
block_68:
                            temp_f29_2 = lbl_803862D8;
                            temp_f31_2 = lbl_803862DC;
                            if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
                                M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) + lbl_80385B00);
                            }
                            var_f1 = M2C_FIELD(arg0, f32 *, 0x210);
                            if (var_f1 > lbl_80389C9C) {
                                var_f1 = lbl_80385B00;
                            }
                            temp_r28_2 = arg0 + 0x350;
                            M2C_FIELD(arg0, f32 *, 0x210) = var_f1;
                            sp8 = lbl_80389C98;
                            spC = lbl_80389C98;
                            sp10 = lbl_80389C98;
                            sp14 = lbl_80389C98;
                            sp18 = lbl_80389C5C;
                            fn_800FAE3C(lbl_80389CA0 + temp_f29_2, lbl_80389CA0 + temp_f31_2, lbl_80389CA4, lbl_80389C80, lbl_80389CA8, lbl_80389C54, lbl_80389C54, lbl_80389C98);
                            fn_8016F89C(temp_r28_2);
                            sp8 = lbl_80389C98;
                            spC = lbl_80389C98;
                            sp10 = lbl_80389C98;
                            sp14 = lbl_80389C98;
                            sp18 = lbl_80389CBC;
                            fn_800FAE3C(lbl_80389CAC + temp_f29_2, lbl_80389CB0 + temp_f31_2, lbl_80389CB4, lbl_80389CA0, lbl_80389CB8, lbl_80389C54, M2C_FIELD(arg0, f32 *, 0x210), lbl_80389C98);
                            fn_8016F89C(temp_r28_2);
                            sp8 = lbl_80389C98;
                            spC = lbl_80389C98;
                            sp10 = lbl_80389C98;
                            sp14 = lbl_80389C54;
                            sp18 = lbl_80389C98;
                            fn_800FAE3C(lbl_80389CC0 + temp_f29_2, lbl_80389CC4 + temp_f31_2, lbl_80389CB4, lbl_80389CC8 * temp_f30, lbl_80389CCC, lbl_80389C64, lbl_80389C54, lbl_80389C98);
                            var_r3 = fn_8016F89C(temp_r28_2);
                        }
                    }
                    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((var_r3 = (u8) &lbl_802A2B60, temp_r0 = M2C_FIELD((u8) &lbl_802A2B60, u8 *, 0x13E), ((temp_r0 == 1) != 0)) || (temp_r0 == 0xA))) {
                        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x228);
                        temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x224);
                        if (temp_f1_3 < temp_f0_4) {
                            M2C_FIELD(arg0, s32 *, 0x220) = 0;
                            M2C_FIELD(arg0, f32 *, 0x228) = (f32) ((lbl_80385B08 * lbl_80389C5C) + M2C_FIELD(arg0, f32 *, 0x228));
                            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x228);
                            var_f0_5 = M2C_FIELD(arg0, f32 *, 0x224);
                            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                            if (temp_f1_4 == var_f0_5) {

                            } else {
                                var_f0_5 = temp_f1_4;
                            }
                            M2C_FIELD(arg0, f32 *, 0x228) = var_f0_5;
                            M2C_FIELD(arg0, f32 *, 0x22C) = (f32) M2C_FIELD(arg0, f32 *, 0x228);
                        } else if ((temp_f1_3 > temp_f0_4) && ((s32) M2C_FIELD(arg0, s32 *, 0x220) == 0)) {
                            M2C_FIELD(arg0, s32 *, 0x220) = 1;
                        }
                        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x220);
                        switch (temp_r0_2) {        /* irregular */
                        default:
                            var_r3 = (u8) M2C_FIELD(arg0, s32 *, 0x220);
                            M2C_FIELD(arg0, s32 *, 0x220) = (s32) (var_r3 + 1);
                            break;
                        case 1:
                            M2C_FIELD(arg0, f32 *, 0x22C) = (f32) M2C_FIELD(arg0, f32 *, 0x228);
                            var_r3 = (u8) M2C_FIELD(arg0, s32 *, 0x220);
                            M2C_FIELD(arg0, s32 *, 0x220) = (s32) (var_r3 + 1);
                            /* fallthrough */
                        case 2:
                            M2C_FIELD(arg0, f32 *, 0x228) = (f32) -((lbl_80385B08 * lbl_80389C5C) - M2C_FIELD(arg0, f32 *, 0x228));
                            temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x228);
                            var_f0_6 = M2C_FIELD(arg0, f32 *, 0x224);
                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                            if (temp_f1_5 == var_f0_6) {

                            } else {
                                var_f0_6 = temp_f1_5;
                            }
                            M2C_FIELD(arg0, f32 *, 0x228) = var_f0_6;
                            if (M2C_FIELD(arg0, f32 *, 0x228) == M2C_FIELD(arg0, f32 *, 0x224)) {
                                M2C_FIELD(arg0, f32 *, 0x230) = (f32) lbl_80389C54;
                                var_r3 = (u8) M2C_FIELD(arg0, s32 *, 0x220);
                                M2C_FIELD(arg0, s32 *, 0x220) = (s32) (var_r3 + 1);
                            }
                            break;
                        case 3:
                            M2C_FIELD(arg0, f32 *, 0x230) = (f32) (M2C_FIELD(arg0, f32 *, 0x230) + lbl_80385B08);
                            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                            if (M2C_FIELD(arg0, f32 *, 0x230) == lbl_80389CD0) {
                                M2C_FIELD(arg0, f32 *, 0x230) = (f32) lbl_80389CD0;
                                var_r3 = (u8) M2C_FIELD(arg0, s32 *, 0x220);
                                M2C_FIELD(arg0, s32 *, 0x220) = (s32) (var_r3 + 1);
                            }
                            break;
                        case 4:
                            M2C_FIELD(arg0, f32 *, 0x22C) = (f32) -((lbl_80385B08 * lbl_80389C5C) - M2C_FIELD(arg0, f32 *, 0x22C));
                            temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x228);
                            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                            if (M2C_FIELD(arg0, f32 *, 0x22C) == temp_f1_6) {
                                M2C_FIELD(arg0, f32 *, 0x22C) = temp_f1_6;
                                M2C_FIELD(arg0, s32 *, 0x220) = 0;
                            }
                            break;
                        }
                        temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x228);
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if (temp_f1_7 == lbl_80389C98) {
                            M2C_FIELD(arg0, s32 *, 0x234) = 2;
                        } else if (temp_f1_7 > lbl_80389CD4) {
                            M2C_FIELD(arg0, s32 *, 0x234) = 1;
                        } else {
                            M2C_FIELD(arg0, s32 *, 0x234) = 0;
                        }
                        temp_r4 = M2C_FIELD(arg0, s32 *, 0x234);
                        if (temp_r4 != 0) {
                            M2C_FIELD(arg0, u32 *, 0x238) = (u32) (M2C_FIELD(arg0, u32 *, 0x238) - (temp_r4 * lbl_80385B04));
                            temp_ret = fn_8015F068(M2C_FIELD(arg0, u32 *, 0x238), (u32) temp_r4, temp_f1_7);
                            var_r3 = temp_ret;
                            M2C_FIELD(arg0, f32 *, 0x24C) = (f32) (lbl_80389CD8 * (lbl_80389C98 + M2C_BITWISE(f32, temp_ret)) * lbl_80389CDC);
                        } else {
                            M2C_FIELD(arg0, f32 *, 0x24C) = (f32) lbl_80389CBC;
                        }
                        temp_f29_3 = M2C_FIELD(arg0, f32 *, 0x228);
                        if (lbl_80389C68 != M2C_FIELD(arg0, f32 *, 0x224)) {
                            temp_r31 = arg0 + 0x3A0;
                            temp_f31_3 = lbl_803862E0;
                            temp_f30_2 = lbl_803862E4;
                            sp8 = lbl_80389C98;
                            spC = lbl_80389C98;
                            sp10 = lbl_80389C98;
                            sp14 = lbl_80389C98;
                            sp18 = lbl_80389C5C;
                            fn_800FAE3C(lbl_80389CA0 + temp_f31_3, lbl_80389CA0 + temp_f30_2, lbl_80389CA4, lbl_80389CE0, lbl_80389CE4, lbl_80389C54, lbl_80389C54, lbl_80389C98);
                            fn_8016F89C(temp_r31);
                            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 9) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xA)) {

                            }
                            sp8 = lbl_80389C98;
                            spC = lbl_80389C98;
                            temp_f28 = lbl_80389CEC + temp_f30_2;
                            sp10 = lbl_80389C54;
                            temp_f27 = lbl_80389CE8 + temp_f31_3;
                            sp14 = lbl_80389C54;
                            sp18 = M2C_FIELD(arg0, f32 *, 0x24C);
                            fn_800FAE3C(temp_f27, temp_f28, lbl_80389CB4, lbl_80389CF0 * M2C_FIELD(arg0, f32 *, 0x22C), lbl_80389CF4, lbl_80389C54, lbl_80389C54, lbl_80389C98);
                            fn_8016F89C(temp_r31);
                            sp8 = lbl_80389C98;
                            spC = lbl_80389CF8;
                            sp10 = lbl_80389CFC;
                            sp14 = lbl_80389C54;
                            sp18 = M2C_FIELD(arg0, f32 *, 0x24C);
                            fn_800FAE3C(temp_f27, temp_f28, lbl_80389CB4, lbl_80389CF0 * temp_f29_3, lbl_80389CF4, lbl_80389C54, lbl_80389C54, lbl_80389C98);
                            fn_8016F89C(temp_r31);
                            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 9) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xA)) {

                            }
                            fn_800FADE0(lbl_80389D00 + temp_f31_3, lbl_80389D04 + temp_f30_2, lbl_80389CB4, lbl_80389CE4, lbl_80389CE4);
                            /* add `extern f32 fn_8016F89C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            var_r3 = fn_8016F89C(temp_r31);
                        }
                    }
                }
            }
        }
    }
    return (u32) var_r3;
}
