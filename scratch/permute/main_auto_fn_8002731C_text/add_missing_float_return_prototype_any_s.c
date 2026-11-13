#include "types.h"

M2C_UNK memset(u32 *, M2C_UNK, M2C_UNK);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_803870B8;
extern const f64 lbl_803870C0;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870D8;
extern f32 lbl_803870E4;
extern const f32 lbl_803870F0;

extern M2C_UNK fn_800264B8;
u32 fn_8002731C(u32 arg0, u32 arg1) {
    s8 sp120;
    f32 sp11C;
    f32 sp118;
    f32 sp114;
    f32 sp110;
    f32 sp10C;
    f32 sp108;
    f32 sp104;
    u32 sp100;
    u32 spFC;
    f32 spF8;
    s32 spF4;
    s32 spF0;
    s32 spEC;
    f32 spE8;
    f32 spE4;
    f32 spE0;
    f32 spDC;
    f32 spD8;
    f32 spD4;
    s16 spD2;
    s16 spD0;
    s16 spCE;
    s16 spCC;
    s16 sp98;
    u32 var_r25;
    s16 sp94;
    s32 sp90;
    s8 sp8C;
    f32 sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    u32 sp6C;
    u8 sp6A;
    s16 sp68;
    s32 sp64;
    s8 sp60;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    u32 sp40;
    f32 sp30;
    f32 sp20;
    M2C_UNK sp18;
    M2C_UNK sp10;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r0;
    s32 temp_r0_2;
    s16 var_r29;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 var_r30;
    u32 temp_r24;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 sp96;
    u32 var_r31;
    u8 temp_r25;
    u8 temp_r31;
    u8 temp_r31_2;
    u8 *temp_r26;
    u8 *temp_r24_2;

    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 saved_reg_f28;
    u32 sp34;
    u32 sp38;
    u32 sp9A;
    u32 sp9C;
    u32 sp9E;
    u32 saved_reg_lr;
    u32 spA0;
    u32 spA4;
    u32 spA8;
    u32 spAC;
    u32 spB0;
    u32 spB4;
    u32 spB8;
    u32 spBC;
    u32 spC0;
    u32 spC4;
    u32 spC8;
    u32 sp24;
    u32 sp28;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x40) = (f64) saved_reg_f28;
    var_r31 = 0;
    var_r29 = 0;
    var_f31 = M2C_FIELD(arg0, f32 *, 0x1C) * lbl_80385B08;
    fn_8015E874(M2C_BITWISE(f32, fn_8015E8DC(var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (var_f31 == lbl_803870F0) {
        M2C_FIELD(arg0, f32 *, 0) = sp30;
        M2C_FIELD(arg0, f32 *, 4) = sp34;
        M2C_FIELD(arg0, f32 *, 8) = sp38;
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x20) - lbl_80385B08;
        M2C_FIELD(arg0, f32 *, 0x20) = temp_f1;
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f1 == lbl_803870B8) {
            var_r31 = 1;
        }
        return var_r31;
    }
    var_r30 = 0;
    var_f29 = M2C_BITWISE(f32, fn_80061F84(arg0, arg0 + 0x10, (u32) &spCC, 0U, 0x10U, lbl_803870E4, var_f31, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */)));
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1E) {
        var_f30 = lbl_803870B8;
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (var_f29 == var_f30) {
            var_f30 = var_f29;
        }
        fn_80076534();
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_ERROR(/* Read from unset register $f1 */) == lbl_803870B8) {
            var_f29 = M2C_ERROR(/* Read from unset register $f1 */) + var_f30;
            spCC = sp98;
            spCE = sp9A;
            spD0 = sp9C;
            spD2 = sp9E;
            spD4 = spA0;
            spD8 = spA4;
            spDC = spA8;
            spE0 = spAC;
            spE4 = spB0;
            spE8 = spB4;
            spEC = spB8;
            spF0 = spBC;
            spF4 = spC0;
            spF8 = spC4;
            spFC = spC8;
        }
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f29 == lbl_803870B8) {
        var_r30 = 1;
        if (spFC != 0) {
            var_r30 = 2;
            sp100 = spFC;
            sp108 = spE0;
            sp10C = spE4;
            sp110 = spE8;
            sp114 = spD4;
            sp118 = spD8;
            sp11C = spDC;
            sp104 = (var_f31 - spF8) / var_f31;
            sp120 = (s8) spD2;
        }
        var_f31 -= var_f29;
        var_r29 = spD2;
        fn_8015E874(M2C_BITWISE(f32, fn_8015E8DC(var_f31 - lbl_803870E4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    }
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) M2C_FIELD(arg0, f32 *, 8);
    fn_8015E8DC(var_f31, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (M2C_FIELD(arg0, f32 *, 0x34) + M2C_FIELD(arg0, f32 *, 0));
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) + M2C_FIELD(arg0, f32 *, 4));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x3C);
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (temp_f1_2 + M2C_FIELD(arg0, f32 *, 8));
    if (fn_80025774(arg0 + 0x24, arg0 + 0x50, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */)) != 0) {
        temp_r30 = M2C_FIELD(arg0, s32 *, 0x74);
        temp_r28 = temp_r30 * 0x28;
        temp_r26 = (u8 *)&lbl_802A3050 + 6;
        temp_r0 = *(temp_r26 + temp_r28);
        if (temp_r0 > 0) {
            temp_r31 = M2C_FIELD(arg0, u8 *, 0x4E);
            temp_r25 = M2C_FIELD(arg0, u8 *, 0x70);
            temp_r24 = M2C_FIELD(arg0, u32 *, 0x50);
            if ((temp_r30 >= 0) && (temp_r30 < 0xA8)) {
                if ((temp_r30 == 0x17) || (temp_r30 == 0x20)) {
                    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C), -1U, 0x400U);
                    temp_r3 = temp_ret;
                    if (temp_r3 != 0) {
                        temp_r3_2 = fn_8001F194((u32) (u16) temp_r30, (u32) (u64) temp_ret);
                        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800264B8);
                        M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
                        M2C_FIELD(temp_r3, s32 *, 0xC0) = temp_r30;
                        M2C_FIELD(temp_r3, s16 *, 0xD4) = (s16) temp_r31;
                        M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_803870B8;
                        M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_803870D8;
                        M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_803870B8;
                        M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_2, s16 *, 6);
                        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
                        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x5C);
                        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x60);
                        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
                        fn_800D335C((u32) &sp18, temp_r3 + 0xD8, 0U, 0x2A2U, arg0 + 0x58, 0U, 0U, 1U, lbl_803870C8);
                    }
                    fn_8009145C(0x85U, arg0 + 0x58, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803870C8, lbl_803870B8);
                } else if (temp_r0 >= 0) {
                    fn_8009145C(0x82U, arg0 + 0x58, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803870C8, lbl_803870B8);
                    fn_800CDEF4(0U, (u32) temp_r30, (u32) temp_r25, arg0 + 0x58, 0U, 1U, lbl_803870C8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                    memset(&sp6C, 0, 0x2C);
                    sp90 = 0xF70;
                    sp6C = temp_r24;
                    sp8C = 1;
                    sp70 = M2C_FIELD(arg0, f32 *, 0x58);
                    sp74 = M2C_FIELD(arg0, f32 *, 0x5C);
                    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x60);
                    sp78 = temp_f1_3;
                    sp7C = (f32) *(temp_r26 + temp_r28);
                    sp94 = (s16) temp_r30;
                    sp96 = temp_r31;
                    fn_80025264((u32) &sp6C, temp_f1_3);
                }
            }
        } else {
            fn_800CDEF4(M2C_FIELD(arg0, u32 *, 0x50), (u32) temp_r30, (u32) M2C_FIELD(arg0, u8 *, 0x70), arg0 + 0x58, arg0 + 0x64, 1U, lbl_803870C8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
        }
        var_r31 = 2;
        M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
        M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x5C);
        M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x60);
    } else {
        M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0x34);
        M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x38);
        M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x3C);
        if ((var_r30 != 0) || ((s32) arg1 != 0)) {
            var_r25 = 0;
            if (var_r30 >= 2) {
                fn_80025960(arg0 + 0x24, (u32) &sp100);
                var_r25 = sp100;
            }
            temp_r30_2 = M2C_FIELD(arg0, s32 *, 0x74);
            temp_r28_2 = temp_r30_2 * 0x28;
            temp_r24_2 = (u8 *)&lbl_802A3050 + 6;
            temp_r0_2 = *(temp_r24_2 + temp_r28_2);
            if (0 < temp_r0_2) {
                temp_r31_2 = M2C_FIELD(arg0, u8 *, 0x4E);
                if ((temp_r30_2 >= 0) && (temp_r30_2 < 0xA8)) {
                    if ((temp_r30_2 == 0x17) || (temp_r30_2 == 0x20)) {
                        temp_ret_2 = fn_8003D1D4((u32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C), -1U, 0x400U);
                        temp_r3_3 = temp_ret_2;
                        if (temp_r3_3 != 0) {
                            /* add `extern f32 fn_8001F194(s32);` at file scope if retail shows a bare `bl` with no conversion */
                            temp_r3_4 = fn_8001F194((u32) (u16) temp_r30_2, (u32) (u64) temp_ret_2);
                            M2C_FIELD(temp_r3_3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800264B8);
                            M2C_FIELD(temp_r3_3, s32 *, 0x2C) = 0;
                            M2C_FIELD(temp_r3_3, s32 *, 0xC0) = temp_r30_2;
                            M2C_FIELD(temp_r3_3, s16 *, 0xD4) = (s16) temp_r31_2;
                            M2C_FIELD(temp_r3_3, f32 *, 0xC4) = (f32) lbl_803870B8;
                            M2C_FIELD(temp_r3_3, f32 *, 0xC8) = (f32) lbl_803870D8;
                            M2C_FIELD(temp_r3_3, f32 *, 0xCC) = (f32) lbl_803870B8;
                            M2C_FIELD(temp_r3_3, f32 *, 0xD0) = (f32) M2C_FIELD(temp_r3_4, s16 *, 6);
                            M2C_FIELD(temp_r3_3, f32 *, 0x80) = sp20;
                            M2C_FIELD(temp_r3_3, f32 *, 0x84) = sp24;
                            M2C_FIELD(temp_r3_3, f32 *, 0x88) = sp28;
                            M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) | 1);
                            fn_800D335C((u32) &sp10, temp_r3_3 + 0xD8, 0U, 0x2A2U, (u32) &sp20, 0U, 0U, 1U, lbl_803870C8);
                        }
                        fn_8009145C(0x85U, (u32) &sp20, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803870C8, lbl_803870B8);
                    } else if (0 <= temp_r0_2) {
                        fn_8009145C(0x82U, (u32) &sp20, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803870C8, lbl_803870B8);
                        fn_800CDEF4(0U, (u32) temp_r30_2, (u32) (u16) var_r29, (u32) &sp20, 0U, 1U, lbl_803870C8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        memset(&sp40, 0, 0x2C);
                        sp40 = var_r25;
                        sp64 = 0xF70;
                        sp60 = 1;
                        sp44 = sp20;
                        sp48 = sp24;
                        sp4C = sp28;
                        sp50 = (f32) *(temp_r24_2 + temp_r28_2);
                        sp68 = (s16) temp_r30_2;
                        sp6A = temp_r31_2;
                        fn_80025264((u32) &sp40, (f32) lbl_803870C0);
                    }
                }
            } else {
                fn_800CDEF4(0U, (u32) temp_r30_2, (u32) (u16) var_r29, (u32) &sp20, 0U, 1U, lbl_803870C8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            }
            var_r31 = 3;
        } else {
            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x20) - lbl_80385B08;
            M2C_FIELD(arg0, f32 *, 0x20) = temp_f1_4;
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (temp_f1_4 == lbl_803870B8) {
                var_r31 = 1;
            }
        }
    }
    return var_r31;
}
