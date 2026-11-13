#include "types.h"

extern M2C_UNK fn_8003E760();
__declspec(section ".data") extern M2C_UNK lbl_8024923C;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B00;
extern u32 lbl_80385B10;
extern s32 lbl_80385B14;
extern f32 lbl_80385E08;
extern s8 lbl_80385E16;
extern s16 lbl_80385E2E;
extern s8 lbl_80385E30;
extern void *lbl_80385F8C;
extern s8 lbl_8038604C;
extern void *lbl_80386068;
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern const f64 lbl_80388E98;
extern const f32 lbl_80388EAC;
extern const f32 lbl_80388F00;
extern const f32 lbl_80388F04;
extern const f32 lbl_80388F0C;
extern const f32 lbl_80388F10;
extern f32 lbl_80388F14;
extern f32 lbl_80388F18;

    extern M2C_UNK jumptable_80249450;
u32 fn_800AB4D0(u32 arg0) {
    f32 temp_f1;
    f32 var_f0;
    s16 temp_r3_3;
    s16 temp_r3_9;
    s32 temp_r0_4;
    s32 temp_r3;
    s32 temp_r3_11;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r7;
    u32 temp_r30;
    u32 temp_r3_2;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r4_2;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r29;
    u32 var_r29_2;
    u32 var_r29_3;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r3_10;
    void *temp_r4_3;

    var_r3 = arg0;
    temp_r30 = var_r3;
    temp_r4 = M2C_FIELD(var_r3, s32 *, 0x34);
    switch (temp_r4) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        if ((u16) M2C_FIELD(temp_r30, u16 *, 8) == 0) {
            if ((s8) M2C_FIELD(temp_r30, u8 *, 0x75) != 0) {
                M2C_FIELD(temp_r30, s32 *, 0x34) = 0xA;
                M2C_FIELD(temp_r30, s32 *, 0xC0) = fn_8003E760();
                return fn_8008FD50(3, 0x16);
            }
            M2C_FIELD(temp_r30, s32 *, 0x34) = (s32) (temp_r4 + 1);
            return var_r3;
        }
        return var_r3;
    case 10:                                        /* switch 1 */
        var_r3 = (u32) &lbl_802A2B60;
        if ((M2C_FIELD((u32) &lbl_802A2B60, u16 *, 0x148) & 0x90) && ((fn_8008FD34() == 9) || (var_r3 = fn_8008FD34(), (((s32) var_r3 == 0) != 0)))) {
            fn_8008FD50(4, 0);
            temp_r3 = M2C_FIELD(temp_r30, s32 *, 0x34) + 1;
            M2C_FIELD(temp_r30, s32 *, 0x34) = temp_r3;
            M2C_FIELD(temp_r30, u32 *, 0x9C) = 0U;
            return (u32) temp_r3;
        }
        /* Duplicate return node #114. Try simplifying control flow for better match */
        return var_r3;
    case 11:                                        /* switch 1 */
        temp_r3_4 = fn_801EFB1C((f32) M2C_FIELD(temp_r30, u32 *, 0x9C) + lbl_80385B00, (f32) lbl_80388E98);
        M2C_FIELD(temp_r30, u32 *, 0x9C) = temp_r3_4;
        if ((f32) temp_r3_4 > lbl_80388F00) {
            fn_8003CE84((u32) &lbl_802B2900, temp_r30);
            return fn_8003CFD0((u32) &lbl_802B2900, temp_r30);
        }
        return fn_8015F4EC(M2C_BITWISE(f32, fn_8015F49C(0x1E, 0xA)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    case 1:                                         /* switch 1 */
        if ((u16) M2C_FIELD(temp_r30, u16 *, 8) == 0) {
            var_r3 = fn_800ABECC(var_r3);
            if ((s32) var_r3 == -1) {
                fn_8003CE84((u32) &lbl_802B2900, temp_r30);
                return fn_8003CFD0((u32) &lbl_802B2900, temp_r30);
            }
            if ((s32) var_r3 != 0) {
                M2C_FIELD(temp_r30, s32 *, 0x34) = (s32) (M2C_FIELD(temp_r30, s32 *, 0x34) + 1);
                if ((s8) M2C_FIELD(temp_r30, u8 *, 0x76) != 0) {
                    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, 0, -1, 0x38);
                    temp_r3_5 = temp_ret;
                    var_r29 = temp_r3_5;
                    if (var_r29 != 0) {
                        M2C_FIELD(var_r29, u16 *, 6) = (u16) (M2C_FIELD(var_r29, u16 *, 6) | 1);
                        fn_8008D8A8(temp_r3_5, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        fn_80073084(var_r29, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
                    } else {
                        var_r29 = 0;
                    }
                    M2C_FIELD(temp_r30, u32 *, 0x3C) = var_r29;
                    temp_r3_6 = fn_8003D1D4((s32) &lbl_802B2900, 0, -1, 0x38);
                    var_r29_2 = temp_r3_6;
                    if (var_r29_2 != 0) {
                        M2C_FIELD(var_r29_2, u16 *, 6) = (u16) (M2C_FIELD(var_r29_2, u16 *, 6) | 1);
                        fn_80072F98(temp_r3_6, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
                    } else {
                        var_r29_2 = 0;
                    }
                    M2C_FIELD(temp_r30, u32 *, 0x40) = var_r29_2;
                    M2C_FIELD(temp_r30, void **, 0x50) = (void *) (fn_800C3A04((void *) temp_r30));
                    fn_800C3E38((s32) M2C_FIELD(temp_r30, void **, 0x50));
                    temp_r3_7 = fn_8003D1D4((s32) &lbl_802B2900, 0, -1, 0x38);
                    var_r29_3 = temp_r3_7;
                    if (var_r29_3 != 0) {
                        fn_8003E968(temp_r3_7, 0U);
                    } else {
                        var_r29_3 = 0;
                    }
                    M2C_FIELD(temp_r30, u32 *, 0x44) = var_r29_3;
                    lbl_80385B10 = M2C_FIELD(temp_r30, u32 *, 0x44);
                    lbl_80385B14 = 0;
                    temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r30, -1, 0x38);
                    M2C_FIELD(&lbl_802A2B60, u32 *, 0x190) = temp_ret_2;
                    fn_800F4F34(M2C_BITWISE(f32, temp_ret_2), ((s32)0), ((s32)0));
                    fn_800D35D0((s32) temp_r30, 0x2EE, 1);
                    fn_800D134C(fn_800D35B8(), (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
                }
                temp_r3_2 = fn_800AC184(temp_r30);
                M2C_FIELD(temp_r30, u32 *, 0x9C) = 0U;
                return temp_r3_2;
            }
            /* Duplicate return node #114. Try simplifying control flow for better match */
            return var_r3;
        }
        /* Duplicate return node #114. Try simplifying control flow for better match */
        return var_r3;
    case 2:                                         /* switch 1 */
        var_r3 = (u32) &lbl_802A2B60;
        temp_r0 = M2C_FIELD((u32) &lbl_802A2B60, u8 *, 0x142);
        if ((temp_r0 == 1) || (temp_r0 == 7)) {
            if (fn_8008FD34() != 9) {
                temp_r3_3 = fn_8008FD34();
                if (temp_r3_3 != 0) {
                    return (u32) temp_r3_3;
                }
            }
            if ((void *) lbl_80386068 != NULL) {
                if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 4) != 0) {
                    if ((s8) M2C_FIELD(temp_r30, u8 *, 0x7F) == 0) {
                        fn_8008FD50(4, 0);
                        M2C_FIELD(temp_r30, u8 *, 0x7F) = -1U;
                    } else {
                        fn_800C3C98((s32) M2C_FIELD(temp_r30, void **, 0x50), 7, 0x29);
                    }
                }
                M2C_FIELD(lbl_80386068, s8 *, 0x40) = 1;
            }
            temp_r5 = M2C_FIELD(temp_r30, s32 *, 0x34) + 1;
            M2C_FIELD(temp_r30, s32 *, 0x34) = temp_r5;
            lbl_8038604C = 1;
            M2C_FIELD(temp_r30, s8 *, 0x81) = 0;
            M2C_FIELD(temp_r30, u8 *, 0x80) = 0U;
            lbl_80385AF4 = 0x3C / (s32) M2C_FIELD(temp_r30, s32 *, 0xA0);
            M2C_FIELD(temp_r30, s32 *, 0xC0) = fn_8003E760(0x3C, 1, temp_r5);
            fn_8003E828(0U);
            fn_8001CE24();
        default:                                    /* switch 1 */
            if ((s8) M2C_FIELD(temp_r30, u8 *, 0x80) == 0) {
                M2C_FIELD(temp_r30, u8 *, 0x80) = 1U;
                fn_8000EA2C(0U, 0U, 0x28U);
            }
            temp_r0_2 = M2C_FIELD(temp_r30, u8 *, 0x8B);
            switch ((s8) temp_r0_2) {               /* switch 2 */
            case 3:                                 /* switch 2 */
            case 6:                                 /* switch 2 */
            case 7:                                 /* switch 2 */
                lbl_80385E30 = 1;
                fn_8008A00C(0);
                break;
            case 5:                                 /* switch 2 */
                if ((s8) M2C_FIELD(temp_r30, u8 *, 0x82) == 0) {
                    ((s32)0);
                    if ((M2C_FIELD(temp_r30, f32 *, 0xAC) + M2C_FIELD(temp_r30, f32 *, 0xA8)) == lbl_80388F04) {
                        temp_f1 = fn_800A0D7C((s32) &jumptable_80249450);
                        lbl_80385E08 = temp_f1;
                        ((s32)0);
                        if (temp_f1 == lbl_80388E8C) {
                            lbl_80385E08 = lbl_80388E8C;
                            M2C_FIELD(temp_r30, u8 *, 0x82) = 1U;
                        }
                    }
                }
                break;
            case 13:                                /* switch 2 */
                if (((s8) M2C_FIELD(temp_r30, u8 *, 0x82) == 0) && ((u32) M2C_FIELD(temp_r30, u32 *, 0x120) >= 7U)) {
                    lbl_80385E2E = 0x800;
                    M2C_FIELD(temp_r30, u8 *, 0x82) = 1U;
                } else if (((s8) M2C_FIELD(temp_r30, u8 *, 0x83) == 0) && ((u32) M2C_FIELD(temp_r30, u32 *, 0x120) >= 2U)) {
                    lbl_80385E2E = 0x400;
                    M2C_FIELD(temp_r30, u8 *, 0x83) = 1U;
                } else if ((s8) M2C_FIELD(temp_r30, u8 *, 0x84) == 0) {
                    lbl_80385E2E = 0x800;
                    M2C_FIELD(temp_r30, u8 *, 0x84) = 1U;
                }
                break;
            case 14:                                /* switch 2 */
                if ((s8) M2C_FIELD(temp_r30, u8 *, 0x82) == 0) {
                    lbl_80385E2E = 0x800;
                    M2C_FIELD(temp_r30, u8 *, 0x82) = 1U;
                }
                break;
            case 15:                                /* switch 2 */
                if ((s8) M2C_FIELD(temp_r30, u8 *, 0x82) == 0) {
                    lbl_80385E2E = 0x800;
                    M2C_FIELD(temp_r30, u8 *, 0x82) = 1U;
                }
                break;
            case 17:                                /* switch 2 */
                if ((s8) M2C_FIELD(temp_r30, u8 *, 0x82) == 0) {
                    ((s32)0);
                    if ((M2C_FIELD(temp_r30, f32 *, 0xAC) + M2C_FIELD(temp_r30, f32 *, 0xA8)) == lbl_80388F0C) {
                        if ((void *) lbl_80385F8C != NULL) {
                            M2C_FIELD(lbl_80385F8C, s16 *, 0x14E) = 2;
                        }
                        M2C_FIELD(temp_r30, u8 *, 0x82) = 1U;
                    }
                }
                break;
            case 36:                                /* switch 2 */
                if ((s8) M2C_FIELD(temp_r30, u8 *, 0x82) == 0) {
                    ((s32)0);
                    if ((M2C_FIELD(temp_r30, f32 *, 0xAC) + M2C_FIELD(temp_r30, f32 *, 0xA8)) == lbl_80388F10) {
                        lbl_80385E16 = 1;
                        M2C_FIELD(temp_r30, u8 *, 0x82) = 1U;
                    }
                }
                break;
            }
            if ((s8) M2C_FIELD(temp_r30, u8 *, 0x77) == 0) {
                if (fn_8009FB20() == 0) {
                    M2C_FIELD(temp_r30, f32 *, 0xB0) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xB0) + lbl_80385B00);
                    M2C_FIELD(temp_r30, f32 *, 0xA8) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xA8) + lbl_80385B00);
                }
                if ((s32) M2C_FIELD(temp_r30, u8 *, 0x80) == 1) {
                    temp_r4_2 = M2C_FIELD(temp_r30, u32 *, 0x120);
                    if (temp_r4_2 >= (u32) (M2C_FIELD(temp_r30, u32 *, 0x124) - 1)) {
                        ((s32)0);
                        if (M2C_FIELD(temp_r30, f32 *, 0xA8) == (f32) (M2C_FIELD(M2C_FIELD((temp_r30 + (temp_r4_2 * 4)), void **, 0x130), s32 *, 0x14) - 0x28)) {
                            M2C_FIELD(temp_r30, u8 *, 0x80) = 2U;
                            fn_8000EA2C(0x28U, 0x14U, 0xAU);
                        }
                    }
                }
                temp_r5_2 = M2C_FIELD(temp_r30, u32 *, 0x120);
                ((s32)0);
                if (M2C_FIELD(temp_r30, f32 *, 0xA8) == (f32) M2C_FIELD(M2C_FIELD((temp_r30 + (temp_r5_2 * 4)), void **, 0x130), u32 *, 0x14)) {
                    temp_r3_8 = temp_r5_2 + 1;
                    M2C_FIELD(temp_r30, u32 *, 0x120) = temp_r3_8;
                    if (temp_r3_8 >= (u32) M2C_FIELD(temp_r30, u32 *, 0x124)) {
                        M2C_FIELD(temp_r30, u8 *, 0x77) = 1U;
                    } else {
                        M2C_FIELD(temp_r30, f32 *, 0xAC) = (f32) (M2C_FIELD(temp_r30, f32 *, 0xAC) + (f32) M2C_FIELD(M2C_FIELD((temp_r30 + (M2C_FIELD(temp_r30, u32 *, 0x120) * 4)), void **, 0x12C), u32 *, 0x14));
                        M2C_FIELD(temp_r30, f32 *, 0xB0) = (f32) lbl_80388E88;
                        M2C_FIELD(temp_r30, f32 *, 0xA8) = (f32) lbl_80388E88;
                    }
                    if ((u32) M2C_FIELD(temp_r30, u32 *, 0x120) >= (u32) (s8) M2C_FIELD(temp_r30, u8 *, 0x7F)) {
                        fn_8008FD50(4, 0);
                        M2C_FIELD(temp_r30, u8 *, 0x7F) = -1U;
                    }
                }
            }
            temp_r4_3 = (u8 *)&lbl_8024923C + ((s8) M2C_FIELD(temp_r30, u8 *, 0x8A) * 0xC);
            temp_r5_3 = M2C_FIELD(temp_r4_3, u32 *, 4);
            if (temp_r5_3 != 0U) {
                temp_r7 = M2C_FIELD(temp_r30, s32 *, 0xB8);
                temp_r3_9 = M2C_FIELD(temp_r5_3 + (temp_r7 * 4), M2C_UNK *, 0);
                ((s32)0);
                if ((f32) temp_r3_9 == lbl_80388E88) {
                    ((s32)0);
                    if ((M2C_FIELD(temp_r30, f32 *, 0xA8) + M2C_FIELD(temp_r30, f32 *, 0xAC)) == (f32) temp_r3_9) {
                        if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 5) != 0) {
                            temp_r3_10 = M2C_FIELD(temp_r30, u8 *, 0x8B);
                            fn_800C3BDC(M2C_FIELD(temp_r30, void **, 0x50), temp_r7 + (7 & ((s32) ~(((s8) temp_r3_10 - 0x1B) | (0x1B - (s8) temp_r3_10)) >> 0x1F)), (s32) (s8) M2C_FIELD(temp_r4_3, u8 *, 2));
                        }
                        temp_r0_3 = M2C_FIELD(temp_r30, u8 *, 0x8B);
                        temp_r0_4 = M2C_FIELD(temp_r30, s32 *, 0xB8) + 1;
                        M2C_FIELD(temp_r30, s32 *, 0xB8) = temp_r0_4;
                        M2C_FIELD(temp_r30, s32 *, 0xE4) = (s32) (temp_r0_4 + (7 & ((s32) ~(((s8) temp_r0_3 - 0x1B) | (0x1B - (s8) temp_r0_3)) >> 0x1F)));
                        if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 5) != 0) {
                            var_f0 = lbl_80388EAC;
                        } else {
                            var_f0 = lbl_80388F14 + (M2C_FIELD(temp_r30, f32 *, 0xA8) + M2C_FIELD(temp_r30, f32 *, 0xAC));
                        }
                        M2C_FIELD(temp_r30, s32 *, 0xE8) = (s32) var_f0;
                    }
                }
            }
            temp_r3_11 = M2C_FIELD(temp_r30, s32 *, 0xE8);
            if (temp_r3_11 < 0) {
                if (fn_800C3AB8((s32) M2C_FIELD(temp_r30, void **, 0x50)) != 0U) {
                    M2C_FIELD(temp_r30, s32 *, 0xE8) = (s32) (lbl_80388E8C + (M2C_FIELD(temp_r30, f32 *, 0xA8) + M2C_FIELD(temp_r30, f32 *, 0xAC)));
                }
            } else if (((s32) M2C_FIELD(temp_r30, s32 *, 0xE4) != 0) && ((f32) temp_r3_11 < (M2C_FIELD(temp_r30, f32 *, 0xA8) + M2C_FIELD(temp_r30, f32 *, 0xAC)))) {
                M2C_FIELD(temp_r30, s32 *, 0xE4) = 0;
            }
            if (M2C_FIELD(temp_r30, f32 *, 0xA8) == lbl_80388E88) {
                fn_800ACE88(M2C_FIELD((temp_r30 + (M2C_FIELD(temp_r30, u32 *, 0x120) * 4)), void **, 0x130));
            }
            if (((s8) M2C_FIELD(temp_r30, u8 *, 0x77) != 0) || (var_r3 = (u32) &lbl_8029A8B0, (((M2C_FIELD((u32) &lbl_8029A8B0, s32 *, 0x10) & 0x1000) == 0) == 0))) {
                var_r3 = fn_8001197C();
                if ((!var_r3) && ((M2C_FIELD(temp_r30, f32 *, 0xAC) + M2C_FIELD(temp_r30, f32 *, 0xA8)) > lbl_80388F18)) {
                    if ((s8) M2C_FIELD(temp_r30, u8 *, 0x76) != 0) {
                        fn_8003CE84((u32) &lbl_802B2900, (u32) lbl_80386068);
                        fn_8003CFD0((u32) &lbl_802B2900, (u32) lbl_80386068);
                    }
                    fn_8003CE84((u32) &lbl_802B2900, temp_r30);
                    var_r3 = fn_8003CFD0((u32) &lbl_802B2900, temp_r30);
                }
            }
            /* Duplicate return node #114. Try simplifying control flow for better match */
            return var_r3;
        }
        /* Duplicate return node #114. Try simplifying control flow for better match */
        return var_r3;
    }
}
