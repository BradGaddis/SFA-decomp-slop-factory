#include "types.h"
extern u32 saved_reg_lr;

f32 fn_80011C68(M2C_UNK *);                         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802C0370;
extern void lbl_80385EEC[];
extern const f32 lbl_80388508;
extern f32 lbl_8038850C;
extern const f32 lbl_80388510;
extern const f32 lbl_80388528;

u32 fn_8008C328(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    M2C_UNK sp8;
    M2C_UNK *var_r3;
    s16 temp_r0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f11_4;
    f32 temp_f11_5;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f5;
    f32 temp_f1_4;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f1_3;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f0;
    f32 var_f25;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    f32 var_f0_2;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    f32 var_f2;
    f32 var_f30;
    f32 var_f31;
    f32 temp_f0;
    s16 temp_r0_2;
    s32 var_r29;
    u32 temp_ret;
    void *temp_r3;
    void *temp_r4;
    void *temp_r5;
    u8 *var_r30;

    u32 saved_reg_f21;
    u32 saved_reg_f22;
    u32 saved_reg_f24;
    u32 saved_reg_f25;
    u32 saved_reg_f26;
    var_f21 = saved_reg_f21;
    var_f22 = saved_reg_f22;
    var_f24 = saved_reg_f24;
    var_f25 = saved_reg_f25;
    var_f26 = saved_reg_f26;
    if ((void *) lbl_80385EEC == NULL) {
        M2C_FIELD(arg4, f32 *, 0) = (f32) lbl_80388508;
        M2C_FIELD(arg4, f32 *, 4) = (f32) lbl_80388508;
        M2C_FIELD(arg4, f32 *, 8) = (f32) lbl_80388508;
        M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) lbl_8038850C;
        M2C_FIELD(arg3, M2C_UNK *, 0) = (f32) lbl_80388508;
        M2C_FIELD(arg6, M2C_UNK *, 0) = (f32) lbl_80388508;
        return -1U;
    }
    var_f23 = lbl_8038850C;
    var_r29 = 0;
    var_r30 = M2C_FIELD(lbl_80385EEC, void **, 0x18);
    var_f29 = var_f23;
    var_f28 = var_f23;
    var_f27 = var_f23;
    var_f30 = var_f23;
    var_f31 = var_f23;
loop_35:
    if (var_r29 < (s32) M2C_FIELD(lbl_80385EEC, u16 *, 8)) {
        if (M2C_FIELD(var_r30, u8 *, 0x100) & 1) {
            temp_r0 = M2C_FIELD(var_r30, s16 *, 0xEA);
            if ((temp_r0 >= 6) && (temp_r0 <= 8)) {
                temp_f1 = M2C_FIELD(var_r30, f32 *, 0xCC);
                if ((temp_f1 > lbl_8038850C) && ((arg5 == 0) || (arg5 != (u32) M2C_FIELD(var_r30, u32 *, 0xC0))) && (arg7 & M2C_FIELD(var_r30, s16 *, 0xFE))) {
                    /* add `extern f32 fn_8008AF3C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret = fn_8008AF3C((u32) var_r30, arg0, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    if (temp_ret != 0) {
                        if ((u32) M2C_FIELD(var_r30, u32 *, 0xC4) != 0U) {
                            fn_800134B4(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                            var_r3 = (int *) (&sp8);
                        } else if ((u32) M2C_FIELD(var_r30, u32 *, 0xC8) != 0U) {
                            fn_800134B4(fn_80011C68(&sp8), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                            var_r3 = &sp8;
                        } else {
                            var_r3 = (int *) (var_r30 + 0x60);
                        }
                        temp_f4 = M2C_FIELD(var_r30, f32 *, 0xCC);
                        temp_f3 = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(var_r3, f32 *, 0x28);
                        temp_f6 = temp_f4 * temp_f4;
                        temp_f2 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(var_r3, f32 *, 0x24);
                        temp_f4_2 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(var_r3, f32 *, 0x2C);
                        temp_f5 = (temp_f4_2 * temp_f4_2) + ((temp_f2 * temp_f2) + (temp_f3 * temp_f3));
                        if (temp_f5 < temp_f6) {
                            var_f1 = lbl_80388508;
                            temp_f8 = M2C_FIELD(var_r30, f32 *, 0xD0);
                            temp_f0 = var_f1 - ((temp_f5 * temp_f5) / (temp_f6 * temp_f6));
                            if (temp_f8 > lbl_8038850C) {
                                temp_f9 = M2C_FIELD(var_r3, f32 *, 0x1C);
                                temp_f8_2 = M2C_FIELD(var_r3, f32 *, 0x18);
                                temp_f10 = M2C_FIELD(var_r3, f32 *, 0x20);
                                temp_f11 = (temp_f4_2 * temp_f10) + ((temp_f2 * temp_f8_2) + (temp_f3 * temp_f9));
                                temp_f7 = -((temp_f9 * temp_f11) - temp_f3);
                                temp_f8_3 = -((temp_f8_2 * temp_f11) - temp_f2);
                                temp_f9_2 = -((temp_f10 * temp_f11) - temp_f4_2);
                                temp_f7_2 = ((temp_f9_2 * temp_f9_2) + ((temp_f8_3 * temp_f8_3) + (temp_f7 * temp_f7))) * __fres(temp_f8 * temp_f8);
                                var_f1 = -((temp_f7_2 * temp_f7_2) - var_f1);
                            }
                            if (var_f1 > lbl_8038850C) {
                                temp_r0_2 = M2C_FIELD(var_r30, s16 *, 0xEA);
                                var_f0 = temp_f0 * var_f1 * M2C_FIELD(var_r30, f32 *, 0x5C);
                                switch (temp_r0_2) { /* irregular */
                                case 6:
                                    var_f26 = M2C_FIELD(var_r30, f32 *, 0x38);
                                    var_f25 = M2C_FIELD(var_r30, f32 *, 0x3C);
                                    var_f24 = M2C_FIELD(var_r30, f32 *, 0x40);
                                    var_f22 = M2C_FIELD(var_r30, f32 *, 0xD4);
                                    var_f21 = M2C_FIELD(var_r30, f32 *, 0xD8);
                                    break;
                                case 7:
                                    temp_f11_2 = (lbl_80388510 * ((M2C_FIELD(arg1, f32 *, 8) * M2C_FIELD(var_r3, f32 *, 0x20)) + ((M2C_FIELD(arg1, f32 *, 0) * M2C_FIELD(var_r3, f32 *, 0x18)) + (M2C_FIELD(arg1, f32 *, 4) * M2C_FIELD(var_r3, f32 *, 0x1C))))) + lbl_80388510;
                                    temp_f12 = lbl_80388508 - temp_f11_2;
                                    var_f26 = (M2C_FIELD(var_r30, f32 *, 0x38) * temp_f11_2) + (M2C_FIELD(var_r30, f32 *, 0x44) * temp_f12);
                                    var_f25 = (M2C_FIELD(var_r30, f32 *, 0x3C) * temp_f11_2) + (M2C_FIELD(var_r30, f32 *, 0x48) * temp_f12);
                                    var_f24 = (M2C_FIELD(var_r30, f32 *, 0x40) * temp_f11_2) + (M2C_FIELD(var_r30, f32 *, 0x4C) * temp_f12);
                                    var_f22 = (M2C_FIELD(var_r30, f32 *, 0xD4) * temp_f11_2) + (M2C_FIELD(var_r30, f32 *, 0xDC) * temp_f12);
                                    var_f21 = (M2C_FIELD(var_r30, f32 *, 0xD8) * temp_f11_2) + (M2C_FIELD(var_r30, f32 *, 0xE0) * temp_f12);
                                    break;
                                case 8:
                                    if (var_f0 > lbl_8038850C) {
                                        temp_f1_2 = (f32) __frsqrte(temp_f5);
                                        temp_f11_3 = temp_f3 * temp_f1_2;
                                        temp_f10_2 = temp_f2 * temp_f1_2;
                                        temp_f1_3 = temp_f4_2 * temp_f1_2;
                                        temp_f4_3 = ((temp_f1_3 * M2C_FIELD(var_r3, f32 *, 0x20)) + ((temp_f10_2 * M2C_FIELD(var_r3, f32 *, 0x18)) + (temp_f11_3 * M2C_FIELD(var_r3, f32 *, 0x1C)))) - M2C_FIELD(var_r30, f32 *, 0xE4);
                                        if (temp_f4_3 > lbl_8038850C) {
                                            var_f0 *= lbl_80388508 / ((lbl_80388528 * temp_f4_3) + lbl_80388508);
                                        }
                                        temp_f11_4 = (lbl_80388510 * ((M2C_FIELD(arg1, f32 *, 8) * temp_f1_3) + ((M2C_FIELD(arg1, f32 *, 0) * temp_f10_2) + (M2C_FIELD(arg1, f32 *, 4) * temp_f11_3)))) + lbl_80388510;
                                        temp_f12_2 = lbl_80388508 - temp_f11_4;
                                        var_f26 = (M2C_FIELD(var_r30, f32 *, 0x38) * temp_f11_4) + (M2C_FIELD(var_r30, f32 *, 0x44) * temp_f12_2);
                                        var_f25 = (M2C_FIELD(var_r30, f32 *, 0x3C) * temp_f11_4) + (M2C_FIELD(var_r30, f32 *, 0x48) * temp_f12_2);
                                        var_f24 = (M2C_FIELD(var_r30, f32 *, 0x40) * temp_f11_4) + (M2C_FIELD(var_r30, f32 *, 0x4C) * temp_f12_2);
                                        var_f22 = (M2C_FIELD(var_r30, f32 *, 0xD4) * temp_f11_4) + (M2C_FIELD(var_r30, f32 *, 0xDC) * temp_f12_2);
                                        var_f21 = (M2C_FIELD(var_r30, f32 *, 0xD8) * temp_f11_4) + (M2C_FIELD(var_r30, f32 *, 0xE0) * temp_f12_2);
                                    } else {
                                        var_f26 = M2C_FIELD(var_r30, f32 *, 0x38);
                                        var_f25 = M2C_FIELD(var_r30, f32 *, 0x3C);
                                        var_f24 = M2C_FIELD(var_r30, f32 *, 0x40);
                                        var_f22 = M2C_FIELD(var_r30, f32 *, 0xD4);
                                        var_f21 = M2C_FIELD(var_r30, f32 *, 0xD8);
                                    }
                                    break;
                                }
                                var_f29 += var_f26 * var_f0;
                                var_f28 += var_f25 * var_f0;
                                var_f27 += var_f24 * var_f0;
                                var_f31 += var_f22 * var_f0;
                                var_f30 += var_f21 * var_f0;
                                var_f23 += var_f0;
                            }
                        }
                    }
                }
            }
        }
        var_r30 = M2C_FIELD(var_r30, void **, 0x18);
        var_r29 += 1;
        goto loop_35;
    }
    if (var_f23 < lbl_80388508) {
        temp_f0_2 = lbl_80388508 - var_f23;
        temp_r5 = (u8 *)&lbl_802C0370 + 0x2B8;
        temp_r4 = (u8 *)&lbl_802C0370 + 0x2A0;
        temp_r3 = (u8 *)&lbl_802C0370 + 0x2C4;
        var_f23 = lbl_80388508;
        M2C_FIELD(arg6, M2C_UNK *, 0) = temp_f0_2;
        temp_f12_3 = (lbl_80388510 * ((M2C_FIELD(arg1, f32 *, 8) * M2C_FIELD(temp_r5, f32 *, 8)) + ((M2C_FIELD(arg1, f32 *, 0) * M2C_FIELD(&lbl_802C0370, f32 *, 0x2B8)) + (M2C_FIELD(arg1, f32 *, 4) * M2C_FIELD(temp_r5, f32 *, 4))))) + lbl_80388510;
        temp_f11_5 = lbl_80388508 - temp_f12_3;
        var_f29 += ((M2C_FIELD(&lbl_802C0370, f32 *, 0x2A0) * temp_f12_3) + (M2C_FIELD(temp_r4, f32 *, 0xC) * temp_f11_5)) * temp_f0_2;
        var_f28 += ((M2C_FIELD(temp_r4, f32 *, 4) * temp_f12_3) + (M2C_FIELD(temp_r4, f32 *, 0x10) * temp_f11_5)) * temp_f0_2;
        var_f27 += ((M2C_FIELD(temp_r4, f32 *, 8) * temp_f12_3) + (M2C_FIELD(temp_r4, f32 *, 0x14) * temp_f11_5)) * temp_f0_2;
        var_f31 += ((M2C_FIELD(&lbl_802C0370, f32 *, 0x2C4) * temp_f12_3) + (M2C_FIELD(temp_r3, f32 *, 8) * temp_f11_5)) * temp_f0_2;
        var_f30 += ((M2C_FIELD(temp_r3, f32 *, 4) * temp_f12_3) + (M2C_FIELD(temp_r3, f32 *, 0xC) * temp_f11_5)) * temp_f0_2;
    } else {
        M2C_FIELD(arg6, M2C_UNK *, 0) = (f32) lbl_8038850C;
    }
    temp_f1_4 = __fres(var_f23);
    var_f0_2 = lbl_8038850C;
    temp_f29 = var_f29 * temp_f1_4;
    temp_f28 = var_f28 * temp_f1_4;
    temp_f27 = var_f27 * temp_f1_4;
    if (temp_f29 < var_f0_2) {

    } else {
        var_f0_2 = lbl_80388508;
        if (var_f0_2 < temp_f29) {

        } else {
            var_f0_2 = temp_f29;
        }
    }
    var_f1_2 = lbl_8038850C;
    if (temp_f28 < var_f1_2) {

    } else {
        var_f1_2 = lbl_80388508;
        if (temp_f28 > var_f1_2) {

        } else {
            var_f1_2 = temp_f28;
        }
    }
    var_f2 = lbl_8038850C;
    if (temp_f27 < var_f2) {

    } else {
        var_f2 = lbl_80388508;
        if (temp_f27 > var_f2) {

        } else {
            var_f2 = temp_f27;
        }
    }
    M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) (var_f31 * temp_f1_4);
    M2C_FIELD(arg3, M2C_UNK *, 0) = (f32) (var_f30 * temp_f1_4);
    M2C_FIELD(arg4, f32 *, 0) = var_f0_2;
    M2C_FIELD(arg4, f32 *, 4) = var_f1_2;
    M2C_FIELD(arg4, f32 *, 8) = var_f2;
    return 0U;
}
