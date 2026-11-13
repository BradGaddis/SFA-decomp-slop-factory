#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern const f32 lbl_803876E4;
extern f32 lbl_803876E8;
extern const f32 lbl_803876EC;

u32 fn_8004600C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s16 spA;
    s16 sp8;
    f32 var_f1;
    s16 *var_r31;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 var_r0;
    s16 var_r3_2;
    s16 var_r4;
    s16 var_r5;
    s16 var_r5_2;
    s16 var_r5_3;
    s32 temp_r27;
    s32 temp_r31;
    s32 var_r0_2;
    s32 var_r27_2;
    u32 temp_r30;
    u32 var_r26;
    u32 var_r27;
    u32 var_r3;
    u8 temp_r0;
    void *temp_r3;
    u32 b0;

    *((s32 *) &var_r3) = arg0;
    temp_r30 = var_r3;
    var_r27 = arg2;
    if ((s16) M2C_FIELD(var_r3, s16 *, 0x268) > 0) {
        var_r3 = temp_r30 + arg1;
        if (((u8) M2C_FIELD(var_r3, u8 *, 0x248) != 0) && ((u8) M2C_FIELD(temp_r30, u8 *, 0x260) == 0)) {
            temp_r31 = arg1 * 4;
            var_r3 = temp_r31 + temp_r30;
            if (!(M2C_FIELD(var_r3, f32 *, 0x274) > lbl_803876A8)) {
                if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x40) {
                    return (u32) &lbl_802A2B60;
                }
                if (fn_8001E258() != 0) {
                    var_r27 = 0x270F;
                }
                if (((u8) M2C_FIELD(temp_r30, u8 *, 0xE6) < 4U) && ((s16) M2C_FIELD((temp_r30 + (arg1 * 2)), s16 *, 0x264) > 0)) {
                    M2C_FIELD((temp_r30 + temp_r31), f32 *, 0x284) = (f32) lbl_803876E4;
                }
                var_r3 = (u32) M2C_FIELD(temp_r30, s16 *, 0x264);
                var_r31 = &sp8;
                sp8 = (s16) var_r3;
                spA = M2C_FIELD(temp_r30, s16 *, 0x266);
                if ((s32) var_r27 > 0) {
                    var_r4 = 0;
                    temp_r3 = (void *)(temp_r30 + (arg1 * 2));
                    M2C_FIELD(temp_r3, s16 *, 0x264) = (s16) (M2C_FIELD(temp_r3, s16 *, 0x264) - var_r27);
                    if ((u8) M2C_FIELD(temp_r30, u8 *, 0x261) != 0) {
                        var_r4 = 1;
                    } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) {
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                            var_r4 = 1;
                        } else if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
                            var_r4 = 1;
                        }
                    }
                    temp_r3_2 = M2C_FIELD(temp_r30, s16 *, 0x264);
                    var_r5 = M2C_FIELD(temp_r30, s16 *, 0x26A);
                    if ((s32) (temp_r3_2 & ~(temp_r3_2 >> 0x1F)) > var_r5) {

                    } else {
                        var_r5 = temp_r3_2 & ~(temp_r3_2 >> 0x1F);
                    }
                    M2C_FIELD(temp_r30, s16 *, 0x264) = var_r5;
                    temp_r3_3 = M2C_FIELD(temp_r30, s16 *, 0x266);
                    var_r5_2 = M2C_FIELD(temp_r30, s16 *, 0x26C);
                    if ((s32) (temp_r3_3 & ~(temp_r3_3 >> 0x1F)) > var_r5_2) {

                    } else {
                        var_r5_2 = temp_r3_3 & ~(temp_r3_3 >> 0x1F);
                    }
                    M2C_FIELD(temp_r30, s16 *, 0x266) = var_r5_2;
                    var_r3_2 = M2C_FIELD(temp_r30, s16 *, 0x268);
                    var_r0 = var_r3_2;
                    if (var_r4 > var_r3_2) {
                        var_r0 = var_r4;
                    }
                    var_r5_3 = M2C_FIELD(temp_r30, s16 *, 0x26E);
                    if (var_r0 > var_r5_3) {

                    } else {
                        if (var_r4 > var_r3_2) {
                            var_r3_2 = var_r4;
                        }
                        var_r5_3 = var_r3_2;
                    }
                    M2C_FIELD(temp_r30, s16 *, 0x268) = var_r5_3;
                    M2C_FIELD(temp_r30, s16 *, 0xEA) = (s16) M2C_FIELD(temp_r30, s16 *, 0x268);
                    M2C_FIELD(temp_r30, s16 *, 0xEC) = (s16) M2C_FIELD(temp_r30, s16 *, 0x26E);
                    M2C_FIELD(temp_r30, s8 *, 0x159) = (s8) (M2C_FIELD(temp_r30, s16 *, 0x264) <= 0);
                    M2C_FIELD(temp_r30, s8 *, 0x15A) = (s8) (M2C_FIELD(temp_r30, s16 *, 0x266) <= 0);
                    if ((s16) M2C_FIELD(temp_r30, s16 *, 0x268) > 0) {
                        fn_800213AC((s32) M2C_FIELD(temp_r30, u8 *, 0xE6), 0, (s32) arg3, (s32) arg4);
                    } else {
                        fn_800213AC((s32) M2C_FIELD(temp_r30, u8 *, 0xE6), 2, (s32) arg3, (s32) arg4);
                    }
                    var_r3 = fn_8001E258();
                    if (((s32) var_r3 == 0) && ((u8) M2C_FIELD(temp_r30, u8 *, 0x100) == 0)) {
                        var_r3 = (u32) &lbl_802A2B60;
                        temp_r0 = M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x13D);
                        var_f1 = (f32) var_r27;
                        switch ((s32) temp_r0) {    /* irregular */
                        case 0:
                            var_f1 /= lbl_803876E8;
                            break;
                        case 1:
                            var_f1 *= lbl_803876EC;
                            break;
                        }
                        temp_r0_2 = M2C_FIELD(temp_r30, s16 *, 0xDE);
                        temp_r27 = (s32) var_f1;
                        if (temp_r0_2 <= temp_r27) {
                            M2C_FIELD(temp_r30, s16 *, 0xDE) = 1;
                        } else {
                            M2C_FIELD(temp_r30, s16 *, 0xDE) = (s16) (temp_r0_2 - temp_r27);
                        }
                    }
                }
                if ((u8) M2C_FIELD(temp_r30, u8 *, 0xE6) < 4U) {
                    var_r26 = temp_r30;
                    var_r27_2 = 0;
                    do {
                        var_r3 = (u32) *var_r31;
                        if ((s16) var_r3 > 0) {
                            if ((s32) var_r3 > 0x12C) {
                                var_r3 = 0;
                            } else if ((s32) var_r3 > 0x96) {
                                var_r3 = 1;
                            } else if ((s16) var_r3 > 0) {
                                var_r3 = 2;
                            } else {
                                var_r3 = 3;
                            }
                            temp_r0_3 = M2C_FIELD(var_r26, s16 *, 0x264);
                            if (temp_r0_3 > 0x12C) {
                                var_r0_2 = 0;
                            } else if (temp_r0_3 > 0x96) {
                                var_r0_2 = 1;
                            } else if (temp_r0_3 > 0) {
                                var_r0_2 = 2;
                            } else {
                                var_r0_2 = 3;
                            }
                            if ((s32) var_r3 < var_r0_2) {
                                var_r3 = fn_80091A44((u32) M2C_FIELD(temp_r30, u8 *, 0xE6), 0x10EU, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                            }
                        }
                        var_r27_2 += 1;
                        var_r26 += 2;
                        var_r31 += 2;
                    } while (var_r27_2 < 2);
                }
                /* Duplicate return node #66. Try simplifying control flow for better match */
                return var_r3;
            }
        }
    }
    return var_r3;
}
