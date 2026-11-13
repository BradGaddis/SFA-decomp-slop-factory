#include "types.h"

u32 fn_80047C18(u32, M2C_UNK);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80227990;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385200;
extern f32 lbl_80385B00;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_8038781C;
extern const f32 lbl_8038782C;
extern f32 lbl_80387834;
extern const f32 lbl_80387844;
extern const f32 lbl_80387848;
extern f32 lbl_8038784C;
extern f32 lbl_80387850;
extern const f32 lbl_80387854;
extern f32 lbl_80387880;
extern const f32 lbl_80387884;
extern const f32 lbl_80387888;
extern const f32 lbl_8038788C;
extern const f32 lbl_803878B8;
extern f32 lbl_803878D8;
extern const f32 lbl_803878DC;
extern f32 lbl_803878E0;

u32 fn_8004DB24(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK spC;
    f32 sp8;
    f32 *var_r27;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29_4;
    f32 temp_f29_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f30_5;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f2;
    f32 var_f30;
    s32 temp_r3;
    s8 var_r29;
    u16 var_r3;
    u32 temp_ret;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r26;
    void __restrict[0] temp_r25;
    void *__restrict temp_r26;
    u8 *var_r28;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) == 0) {
        fn_800459F0((void *) arg0);
        M2C_FIELD(arg0, s8 *, 0x158) = 1;
        M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
    }
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) -((lbl_8038788C * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x204));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x204);
    if (temp_f1 < lbl_8038780C) {
        M2C_FIELD(arg0, f32 *, 0x204) = (f32) lbl_8038780C;
    }
    var_f30 = M2C_FIELD(arg0, f32 *, 0x134);
    sp8 = M2C_FIELD(arg0, f32 *, 0x138);
    temp_f29 = M2C_FIELD(arg0, f32 *, 0x13C);
    temp_f31 = M2C_BITWISE(f32, fn_800456D8(arg0, (u32) &sp8, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), temp_f1, lbl_80385B00, lbl_8038788C, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */)));
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) ((lbl_80387844 * lbl_80385B00 * sp8) + M2C_FIELD(arg0, f32 *, 0x2C8));
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x2C8);
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) -((lbl_80387848 * (lbl_80385B00 * temp_f2)) - temp_f2);
    if ((var_f30 > lbl_8038782C) && (temp_f29 > lbl_8038780C)) {
        var_f30 += lbl_803878B8 * ((var_f30 - lbl_8038782C) * temp_f29);
    }
    if ((var_f30 < lbl_80387888) && (temp_f29 < lbl_8038780C)) {
        var_f30 = -((lbl_803878B8 * ((lbl_8038782C + var_f30) * temp_f29)) - var_f30);
    }
    temp_f30 = lbl_8038784C * lbl_80385B00 * var_f30;
    M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C4) - temp_f30);
    M2C_FIELD(arg0, f32 *, 0x2C4) = M2C_BITWISE(f32, fn_8003C844(M2C_FIELD(arg0, f32 *, 0x2C4)));
    temp_f3 = lbl_80387834 * temp_f30;
    var_f2 = lbl_803878D8 * temp_f29 * lbl_80385B00;
    if (temp_f3 < lbl_8038780C) {
        var_f1 = -temp_f3;
    } else {
        var_f1 = temp_f3;
    }
    if (var_f2 < lbl_8038780C) {
        var_f0 = -var_f2;
    } else {
        var_f0 = var_f2;
    }
    if (var_f0 < var_f1) {
        var_f2 = temp_f3;
    }
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) (M2C_FIELD(arg0, f32 *, 0x2CC) + (var_f2 + temp_f31));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2CC);
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) -((lbl_8038788C * (lbl_80385B00 * temp_f1_2)) - temp_f1_2);
    fn_80050C20((void *) arg0);
    fn_800507D0(arg0);
    fn_8004EC34(arg0, 0U, lbl_8038780C, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    if (M2C_FIELD(arg0, f32 *, 0x84) > M2C_FIELD(fn_8005751C(), f32 *, 0xC)) {
        temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(fn_8005751C(), f32 *, 0xC);
        temp_f29_2 = M2C_FIELD(fn_8005751C(), f32 *, 0xC);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - M2C_BITWISE(f32, fn_8003C370(lbl_8038780C, M2C_FIELD(fn_8005751C(), f32 *, 0x14) - temp_f29_2, lbl_80387850, lbl_80387850, temp_f30_2)));
    }
    var_f1_2 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
    if (M2C_FIELD(arg0, f32 *, 0x84) < var_f1_2) {
        temp_f30_3 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(fn_8005751C(), f32 *, 0x10);
        temp_f29_3 = M2C_FIELD(fn_8005751C(), f32 *, 0x10);
        var_f1_2 = M2C_BITWISE(f32, fn_8003C370(lbl_8038780C, -M2C_FIELD(fn_8005751C(), f32 *, 0x18) + temp_f29_3, lbl_80387850, lbl_80387850, temp_f30_3));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - var_f1_2);
    }
    fn_80046ABC(arg0, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    var_f1_3 = lbl_80387854;
    if (M2C_FIELD(arg0, f32 *, 0x110) < (var_f1_3 * M2C_FIELD(arg0, f32 *, 0x118))) {
        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_8038780C;
    }
    if (M2C_FIELD(arg0, u16 *, 0x132) & 0x4000) {
        fn_800472AC(arg0);
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x3D4);
        if ((temp_r3 >= 0) && (fn_80090D98((u32) temp_r3) != 0)) {
            M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        }
        var_f1_3 = M2C_BITWISE(f32, fn_800328A8(arg0, 0U, (u32) ((u8 *)&lbl_80227990 + 0x48 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18))));
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x268) <= 0) {
        return fn_80047C18(arg0, 8);
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x128) != 0U) {
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 1)) {
            temp_r25 = M2C_FIELD(arg0, void **, 0x2C0);
            var_r28 = (u8 *)&lbl_80227990 + 0x78;
            temp_f30_4 = M2C_FIELD(arg0, f32 *, 0x2C4);
            temp_r26 = (u8 *)&lbl_80227990 + 0x90;
            var_r29 = 0;
            var_r27 = &lbl_80385200;
loop_37:
            temp_f1_3 = M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            var_f1_3 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            if (var_f1_3 < temp_f1_3) {
                if (M2C_BITWISE(f32, fn_8003C7E8(*var_r27 - temp_f30_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */))) < lbl_8038780C) {
                    var_f1_3 = -M2C_BITWISE(f32, fn_8003C7E8(*var_r27 - temp_f30_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)));
                } else {
                    var_f1_3 = M2C_BITWISE(f32, fn_8003C7E8(*var_r27 - temp_f30_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)));
                }
                if ((var_f1_3 < lbl_80387884) && (temp_f2_2 = M2C_FIELD(var_r28, f32 *, 0), var_f1_3 = M2C_FIELD(&lbl_80227990, f32 *, 0x90), temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x80), (((temp_f2_2 - var_f1_3) < temp_f3_2) != 0)) && ((temp_f2_2 + var_f1_3) > temp_f3_2) && (temp_f2_3 = M2C_FIELD(var_r28, f32 *, 4), var_f1_3 = M2C_FIELD(temp_r26, f32 *, 4), temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x84), (((temp_f2_3 - var_f1_3) < temp_f3_3) != 0)) && ((temp_f2_3 + var_f1_3) > temp_f3_3) && (temp_f2_4 = M2C_FIELD(var_r28, f32 *, 8), var_f1_3 = M2C_FIELD(temp_r26, f32 *, 8), temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x88), (((temp_f2_4 - var_f1_3) < temp_f3_4) != 0)) && ((temp_f2_4 + var_f1_3) > temp_f3_4)) {
                    var_r0 = 1U;
                } else {
                    goto block_49;
                }
            } else {
block_49:
                var_r0 = 0U;
            }
            if (var_r0 != 0U) {

            } else {
                var_r29 += 1;
                var_r27 += 4;
                var_r28 += 0xC;
                if (var_r29 >= 2) {
                    var_r29 = -1;
                } else {
                    goto loop_37;
                }
            }
            if (var_r29 >= 0) {
                M2C_FIELD(arg0, s8 *, 0x260) = 1;
                M2C_FIELD(temp_r25, s8 *, 0xA4) = var_r29;
                return fn_80047C18(arg0, 0xB);
            }
            goto block_56;
        }
block_56:
        var_r26 = 0U;
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x330) == lbl_803878DC) {
            if (M2C_FIELD(arg0, u16 *, 0x132) & 0x80) {
                M2C_FIELD(arg0, s32 *, 0x30C) = 1;
                var_r26 = 1U;
                M2C_FIELD(arg0, s32 *, 0x310) = 0;
            }
            if (M2C_FIELD(arg0, u16 *, 0x132) & 0x40) {
                var_r26 = 1U;
                M2C_FIELD(arg0, s32 *, 0x30C) = 0;
                M2C_FIELD(arg0, s32 *, 0x310) = 0;
            }
        }
        temp_f29_4 = M2C_FIELD(fn_8005751C(), f32 *, 8);
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x80);
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x88);
        var_f1_4 = temp_f1_4 * temp_f1_4;
        temp_f2_5 = M2C_FIELD(fn_8005751C(), f32 *, 8) * temp_f29_4;
        if (((var_f1_4 + (temp_f0 * temp_f0)) > temp_f2_5) || (temp_ret = fn_8006F280(arg0 + 0x80, 0U, var_f1_4, temp_f2_5), var_f1_4 = M2C_BITWISE(f32, temp_ret), ((temp_ret < 0) != 0))) {
            var_r0_2 = 1U;
        } else {
            var_r0_2 = 0U;
        }
        if (var_r0_2 != 0U) {
            var_r26 = 1U;
            M2C_FIELD(arg0, s32 *, 0x30C) = 1;
            M2C_FIELD(arg0, s32 *, 0x310) = 1;
        }
        if (var_r26 != 0U) {
            M2C_FIELD(arg0, f32 *, 0x314) = (f32) ((f32) fn_8015F1BC(-M2C_FIELD(arg0, f32 *, 0x80), -M2C_FIELD(arg0, f32 *, 0x88), M2C_ERROR(/* Read from unset register $f3 */)) / lbl_8038781C);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x30C) == 1) {
                fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x110U, 0U, 0U, 0U, lbl_80387808, lbl_8038780C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                return fn_80047C18(arg0, 5);
            }
            fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x111U, 0U, 0U, 0U, lbl_80387808, lbl_8038780C, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            return fn_80047C18(arg0, 6);
        }
        var_r3 = M2C_FIELD(arg0, u16 *, 0x132);
        if (var_r3 & 0x800) {
            M2C_FIELD(arg0, f32 *, 0x2D4) = (f32) lbl_803878E0;
            return fn_80047C18(arg0, 7);
        }
        if (var_r3 & 0x1000) {
            M2C_FIELD(arg0, f32 *, 0x2D4) = (f32) lbl_80387850;
            return fn_80047C18(arg0, 7);
        }
        if (var_r3 & 0x2000) {
            if (fn_8004E73C(arg0, var_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)) != 0) {
                return fn_80047C18(arg0, 4);
            }
            return fn_80104778((u32) M2C_FIELD(arg0, u8 *, 0xE6));
        }
        /* Duplicate return node #81. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    temp_f30_5 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f31_2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f29_5 = lbl_80387880 + M2C_FIELD(fn_8005751C(), f32 *, 8);
    var_r3 = fn_8005751C();
    if (((temp_f30_5 * temp_f30_5) + (temp_f31_2 * temp_f31_2)) > ((lbl_80387880 + M2C_FIELD(var_r3, f32 *, 8)) * temp_f29_5)) {
        fn_8003CE84((u32) &lbl_802B2900, arg0);
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    return (u32) var_r3;
}
