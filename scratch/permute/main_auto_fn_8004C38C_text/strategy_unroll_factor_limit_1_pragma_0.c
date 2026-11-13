#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 fn_80083B94();
extern u32 sp154;
extern u32 spBA;

u32 fn_80047C18(u32, M2C_UNK);                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802279D8;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_803851F8;
extern const f32 lbl_80385B00;
extern const f32 lbl_80385B08;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387810;
extern const f32 lbl_80387814;
extern const f32 lbl_8038781C;
extern f32 lbl_8038782C;
extern const f32 lbl_80387830;
extern const f32 lbl_80387834;
extern const f32 lbl_8038783C;
extern f32 lbl_80387844;
extern f32 lbl_80387848;
extern const f32 lbl_8038784C;
extern const f32 lbl_80387870;
extern const f32 lbl_80387888;
extern f32 lbl_8038788C;
extern const f32 lbl_80387890;
extern const f32 lbl_80387894;
extern const f32 lbl_80387898;

u32 fn_8004C38C(u32 arg0) {
    M2C_UNK spE8;
    M2C_UNK spB4;
    M2C_UNK sp80;
    f32 sp7C;
    s32 sp78;
    s32 sp74;
    M2C_UNK sp68;
    M2C_UNK sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    s32 sp4C;
    s32 sp48;
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    M2C_UNK sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 var_f0;
    f32 var_f2;
    f32 var_f3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_9;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r3;
    u8 temp_r3_4;
    u8 temp_r3_8;

    M2C_FIELD(arg0, f32 *, 0x300) = (f32) (M2C_FIELD(arg0, f32 *, 0x300) - lbl_80385B08);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2AC);
    switch (temp_r0) {                              /* irregular */
    case 0:
        if ((u8) M2C_FIELD(arg0, u8 *, 0xE6) < 4U) {
            fn_800809E4(M2C_FIELD(arg0, void **, 0xF0), 0xD3);
        }
        var_f0 = lbl_80387870;
        M2C_FIELD(arg0, s8 *, 0x157) = 0;
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x110);
        if (var_f0 < temp_f1) {

        } else {
            var_f0 = temp_f1;
        }
        M2C_FIELD(arg0, f32 *, 0x110) = var_f0;
        M2C_FIELD(arg0, f32 *, 0x300) = (f32) lbl_8038783C;
        M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
        /* fallthrough */
    case 1:
        if (M2C_FIELD(arg0, f32 *, 0x300) < lbl_80387814) {
            sp48 = 0;
            sp4C = -1;
            fn_800D335C((u32) &sp40, (u32) &sp48, arg0, 0x12BU, 0U, 0U, 0U, 1U, lbl_80387814);
            sp38 = sp48;
            sp3C = sp4C;
            fn_800D2D78(&sp38, arg0 + 0x70);
            M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
        }
        /* fallthrough */
    case 2:
        if ((u8) M2C_FIELD(arg0, u8 *, 0x2D1) == 0) {
            if ((M2C_BITWISE(f32, fn_80066520(arg0 + 0x80, (u32) &spB4, arg0, 0x7FFU, M2C_ERROR(/* Read from unset register $f1 */))) > (M2C_FIELD(arg0, f32 *, 0x84) - *((u8 *)&lbl_803851F8 + (M2C_FIELD(arg0, u8 *, 0x155) * 4)))) && (spBA == 0x1F)) {
                var_r0 = 1U;
            } else {
                var_r0 = 0U;
            }
            if (var_r0 == 0U) {
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x300) != lbl_8038780C) {
                    sp50 = lbl_8038780C;
                    sp54 = lbl_80387810;
                    sp58 = lbl_8038780C;
                    fn_80076534();
                    if (M2C_ERROR(/* Read from unset register $f1 */) > lbl_8038780C) {
                        var_r0_2 = 1U;
                    } else {
                        var_r0_2 = 0U;
                    }
                    if (var_r0_2 != 0U) {
                        goto block_28;
                    }
                default:
                    temp_f31 = M2C_BITWISE(f32, fn_800456D8(arg0, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */)));
                    if ((s8) M2C_FIELD(fn_8005751C(), u8 *, 0x1C) == 0) {
                        M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) ((lbl_80387844 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x2C8));
                    }
                    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2C8);
                    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) -((lbl_80387848 * (lbl_80385B00 * temp_f1_2)) - temp_f1_2);
                    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x266) - M2C_FIELD(arg0, s16 *, 0x264);
                    if (!temp_r0_2) {
                        var_f3 = lbl_8038780C;
                    } else if (temp_r0_2 > 0) {
                        var_f3 = lbl_80387888;
                    } else {
                        var_f3 = lbl_8038782C;
                    }
                    temp_f30 = lbl_8038784C * lbl_80385B00 * var_f3;
                    M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C4) - temp_f30);
                    M2C_FIELD(arg0, f32 *, 0x2C4) = M2C_BITWISE(f32, fn_8003C844(M2C_FIELD(arg0, f32 *, 0x2C4)));
                    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) (M2C_FIELD(arg0, f32 *, 0x2CC) + ((lbl_80387834 * temp_f30) + temp_f31));
                    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x2CC);
                    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) -((lbl_8038788C * (lbl_80385B00 * temp_f1_3)) - temp_f1_3);
                    fn_8004A49C(arg0);
                    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x110);
                    var_f2 = lbl_80387890;
                    if (temp_f1_4 < var_f2) {
                        M2C_FIELD(arg0, f32 *, 0x110) = (f32) (temp_f1_4 + lbl_80387894);
                        temp_f0 = M2C_FIELD(arg0, f32 *, 0x110);
                        if (temp_f0 > var_f2) {

                        } else {
                            var_f2 = temp_f0;
                        }
                        M2C_FIELD(arg0, f32 *, 0x110) = var_f2;
                    }
                    sp74 = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C4));
                    sp78 = -(s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C8));
                    sp7C = M2C_FIELD(arg0, f32 *, 0x110) * lbl_80385B00;
                    fn_8003C754(&sp68, &sp74);
                    temp_f31_2 = M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                    fn_8015E904(&sp5C, &sp68);
                    temp_f1_5 = M2C_BITWISE(f32, fn_80061F84(arg0 + 0x80, (u32) &sp5C, (u32) &spE8, arg0, 2U, lbl_80387830, lbl_80387898 + temp_f31_2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (temp_f1_5 == lbl_8038780C) {
                        var_r3 = fn_80047C18(arg0, 9);
                        temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x2AC);
                        if (temp_r0_3 != 1) {
                            if (temp_r0_3 < 1) {
                                if (temp_r0_3 < 0) {
                                    return var_r3;
                                }
                                M2C_FIELD(&lbl_802A2D20, s8 *, 2) = 0;
                                fn_8009145C(0x112U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_80387808, lbl_8038780C);
                                fn_8004827C((s32) arg0);
                                fn_800D31D8(arg0 + 0x3DC, 1U, lbl_80387810, M2C_ERROR(/* Read from unset register $f2 */));
                                sp8 = 0;
                                spC = -1;
                                fn_800D335C((u32) &sp10, (u32) &sp8, arg0, 0x12CU, 0U, 0U, 0U, 1U, lbl_80387814);
                                sp18 = sp8;
                                sp1C = spC;
                                fn_800D2D78(&sp18, arg0 + 0x70);
                                M2C_FIELD(arg0, s8 *, 0x157) = 0;
                                M2C_FIELD(arg0, s8 *, 0x156) = 0;
                                temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x3D4);
                                if ((temp_r3_3 >= 0) && (fn_80090D98((u32) temp_r3_3) != 0)) {
                                    M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
                                }
                                temp_r3_4 = M2C_FIELD(arg0, u8 *, 0xE6);
                                if (temp_r3_4 < 4U) {
                                    fn_8012632C((u32) temp_r3_4, 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                                    fn_800472AC(arg0);
                                    temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x3D4);
                                    if ((temp_r3_5 >= 0) && (fn_80090D98((u32) temp_r3_5) != 0)) {
                                        M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
                                    }
                                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
                                        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                                    }
                                    fn_800328A8(arg0, 0U, (u32) ((u8 *)&lbl_802279D8 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18)));
                                }
                                M2C_FIELD(arg0, s8 *, 0xF8) = 1;
                                M2C_FIELD(arg0, f32 *, 0x3E4) = (f32) lbl_8038783C;
                                temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x2AC);
                                M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (temp_r3_2 + 1);
                                return (u32) temp_r3_2;
                            }
                            /* Duplicate return node #88. Try simplifying control flow for better match */
                            return var_r3;
                        }
                        M2C_FIELD(arg0, f32 *, 0x3E4) = (f32) (M2C_FIELD(arg0, f32 *, 0x3E4) - lbl_80385B08);
                        if (M2C_FIELD(arg0, f32 *, 0x3E4) < lbl_8038780C) {
                            fn_8003CE84((u32) &lbl_802B2900, arg0);
                            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
                        }
                        /* Duplicate return node #88. Try simplifying control flow for better match */
                        return var_r3;
                    }
                    var_r3 = fn_8015E874(temp_f1_5, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    M2C_FIELD(arg0, s32 *, 0x90) = (s32) -sp78;
                    M2C_FIELD(arg0, s32 *, 0x94) = sp74;
                    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2CC));
                    if (M2C_FIELD(arg0, u16 *, 0x132) & 0x4000) {
                        fn_800472AC(arg0);
                        temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x3D4);
                        if ((temp_r3_6 >= 0) && (fn_80090D98((u32) temp_r3_6) != 0)) {
                            M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
                        }
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
                            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                        }
                        var_r3 = fn_800328A8(arg0, 0U, (u32) ((u8 *)&lbl_802279D8 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18)));
                    }
                    /* Duplicate return node #88. Try simplifying control flow for better match */
                    return var_r3;
                }
            }
            goto block_28;
        }
block_28:
        var_r3 = fn_80047C18(arg0, 9);
        temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x2AC);
        if (temp_r0_4 != 1) {
            if (temp_r0_4 < 1) {
                if (temp_r0_4 < 0) {
                    return var_r3;
                }
                M2C_FIELD(&lbl_802A2D20, s8 *, 2) = 0;
                fn_8009145C(0x112U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_80387808, lbl_8038780C);
                fn_8004827C((s32) arg0);
                fn_800D31D8(arg0 + 0x3DC, 1U, lbl_80387810, M2C_ERROR(/* Read from unset register $f2 */));
                sp20 = 0;
                sp24 = -1;
                fn_800D335C((u32) &sp28, (u32) &sp20, arg0, 0x12CU, 0U, 0U, 0U, 1U, lbl_80387814);
                sp30 = sp20;
                sp34 = sp24;
                fn_800D2D78(&sp30, arg0 + 0x70);
                M2C_FIELD(arg0, s8 *, 0x157) = 0;
                M2C_FIELD(arg0, s8 *, 0x156) = 0;
                temp_r3_7 = M2C_FIELD(arg0, s32 *, 0x3D4);
                if ((temp_r3_7 >= 0) && (fn_80090D98((u32) temp_r3_7) != 0)) {
                    M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
                }
                temp_r3_8 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r3_8 < 4U) {
                    fn_8012632C((u32) temp_r3_8, 2U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                    fn_800472AC(arg0);
                    temp_r3_9 = M2C_FIELD(arg0, s32 *, 0x3D4);
                    if ((temp_r3_9 >= 0) && (fn_80090D98((u32) temp_r3_9) != 0)) {
                        M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
                    }
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
                        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
                    }
                    fn_800328A8(arg0, 0U, (u32) ((u8 *)&lbl_802279D8 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18)));
                }
                M2C_FIELD(arg0, s8 *, 0xF8) = 1;
                M2C_FIELD(arg0, f32 *, 0x3E4) = (f32) lbl_8038783C;
                temp_r3 = M2C_FIELD(arg0, s32 *, 0x2AC);
                M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (temp_r3 + 1);
                return (u32) temp_r3;
            }
            /* Duplicate return node #88. Try simplifying control flow for better match */
            return var_r3;
        }
        M2C_FIELD(arg0, f32 *, 0x3E4) = (f32) (M2C_FIELD(arg0, f32 *, 0x3E4) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x3E4) < lbl_8038780C) {
            fn_8003CE84((u32) &lbl_802B2900, arg0);
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        return var_r3;
    }
}
