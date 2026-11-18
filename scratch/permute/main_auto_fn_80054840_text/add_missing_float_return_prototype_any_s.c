#include "types.h"

extern f32 lbl_80385B00;
extern const f32 lbl_80387918;
extern f32 lbl_80387930;
extern const f32 lbl_80387938;
extern f32 lbl_80387944;
extern const f32 lbl_8038794C;
extern f32 lbl_803879B4;

void fn_80054840(u32 arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f3;
    u8 temp_r3;
    f32 var_f4;
    f32 var_f4_2;
    s16 temp_r0;

    if (fn_8001D1C4() != 0) {
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(arg0, f32 *, 0x114);
        M2C_FIELD(arg0, s16 *, 0x384) = 1;
        M2C_FIELD(arg0, s8 *, 0x386) = 0;
    } else if ((u8) M2C_FIELD(arg0, u8 *, 0x12C) == 1) {
        if (M2C_FIELD(arg0, u16 *, 0x132) & 0x20) {
            if ((s16) M2C_FIELD(arg0, s16 *, 0x384) < 2) {
                M2C_FIELD(arg0, s16 *, 0x384) = 2;
                M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s8 *, 0xA0) = 1;
                temp_r3 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r3 < 4U) {
                    fn_8012632C((s32) temp_r3, 1);
                }
            } else {
                M2C_FIELD(arg0, s16 *, 0x384) = 1;
            }
            M2C_FIELD(arg0, s8 *, 0x386) = 1;
        }
        if (M2C_FIELD(arg0, f32 *, 0x140) < lbl_80387944) {
            M2C_FIELD(arg0, u8 *, 0x387) = 0U;
            if ((s16) M2C_FIELD(arg0, s16 *, 0x384) == 0) {
                M2C_FIELD(arg0, s16 *, 0x384) = 1;
                M2C_FIELD(arg0, s8 *, 0x386) = 1;
            }
        } else if ((M2C_FIELD(arg0, f32 *, 0x380) > (lbl_803879B4 * lbl_80385B00)) && ((u8) M2C_FIELD(arg0, u8 *, 0x387) == 0)) {
            M2C_FIELD(arg0, s16 *, 0x384) = 0;
            M2C_FIELD(arg0, s8 *, 0x386) = 1;
        }
    } else {
        if ((M2C_FIELD(arg0, u16 *, 0x132) & 0x20) && ((s16) M2C_FIELD(arg0, s16 *, 0x384) < 2)) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s8 *, 0xA0) = 1;
            M2C_FIELD(arg0, s16 *, 0x384) = (s16) (M2C_FIELD(arg0, s16 *, 0x384) + 1);
            M2C_FIELD(arg0, s8 *, 0x386) = 1;
        }
        if (M2C_FIELD(arg0, u16 *, 0x132) & 0x400) {
            M2C_FIELD(arg0, s16 *, 0x384) = 0;
            M2C_FIELD(arg0, s8 *, 0x386) = 1;
        }
    }
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x384);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {
                return;
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x12C) == 1) {
                /* add `extern f32 fn_8003C180(s32);` at file scope if retail shows a bare `bl` with no conversion */
                var_f1 = fn_8003C180(0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            } else {
                var_f1 = lbl_8038794C * M2C_FIELD(arg0, f32 *, 0x114);
            }
            temp_f4 = M2C_FIELD(arg0, f32 *, 0x110);
            if (temp_f4 > var_f1) {
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x124) * lbl_80385B00)) - temp_f4);
                temp_f0 = M2C_FIELD(arg0, f32 *, 0x110);
                if (var_f1 > temp_f0) {

                } else {
                    var_f1 = temp_f0;
                }
                M2C_FIELD(arg0, f32 *, 0x110) = var_f1;
                fn_8004817C((void *) arg0);
            } else if (temp_f4 < var_f1) {
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x120) * lbl_80385B00)) + temp_f4);
                temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x110);
                if (temp_f0_2 > var_f1) {

                } else {
                    var_f1 = temp_f0_2;
                }
                M2C_FIELD(arg0, f32 *, 0x110) = var_f1;
                fn_80048190((void *) arg0);
            }
            M2C_FIELD(arg0, f32 *, 0x380) = (f32) -((lbl_80387938 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x380));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x380) == lbl_80387918) {
                M2C_FIELD(arg0, s16 *, 0x384) = 1;
                M2C_FIELD(arg0, s8 *, 0x386) = 0;
                M2C_FIELD(arg0, u8 *, 0x387) = 1U;
                M2C_FIELD(arg0, f32 *, 0x380) = (f32) lbl_80387918;
            }
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x380);
            if (temp_f2 > (lbl_803879B4 * lbl_80385B00)) {
                fn_8004A6E8(arg0, -1U, lbl_803879B4, temp_f2);
                return;
            }
            fn_8004A6E8(arg0, 0U, lbl_803879B4, temp_f2);
            return;
        }
        if (temp_r0 < 3) {
            temp_f3 = M2C_FIELD(arg0, f32 *, 0x110);
            var_f4 = lbl_8038794C * M2C_FIELD(arg0, f32 *, 0x11C);
            if (temp_f3 > var_f4) {
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x124) * lbl_80385B00)) - temp_f3);
                temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x110);
                if (var_f4 > temp_f0_3) {

                } else {
                    var_f4 = temp_f0_3;
                }
                M2C_FIELD(arg0, f32 *, 0x110) = var_f4;
            } else if (temp_f3 < var_f4) {
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x120) * lbl_80385B00)) + temp_f3);
                temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x110);
                if (temp_f0_4 > var_f4) {

                } else {
                    var_f4 = temp_f0_4;
                }
                M2C_FIELD(arg0, f32 *, 0x110) = var_f4;
            }
            fn_80048190((void *) arg0);
            temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x380);
            M2C_FIELD(arg0, f32 *, 0x380) = (f32) (temp_f2_2 - lbl_80385B00);
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x380);
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (temp_f1 == lbl_80387918) {
                M2C_FIELD(arg0, s16 *, 0x384) = 1;
                M2C_FIELD(arg0, s8 *, 0x386) = 0;
                M2C_FIELD(arg0, f32 *, 0x380) = (f32) lbl_80387918;
            }
            fn_8004A6E8(arg0, 1U, temp_f1, temp_f2_2);
        }
        return;
    }
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x110);
    var_f4_2 = lbl_8038794C * M2C_FIELD(arg0, f32 *, 0x118);
    if (temp_f3_2 > var_f4_2) {
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x124) * lbl_80385B00)) - temp_f3_2);
        temp_f0_5 = M2C_FIELD(arg0, f32 *, 0x110);
        if (var_f4_2 > temp_f0_5) {

        } else {
            var_f4_2 = temp_f0_5;
        }
        M2C_FIELD(arg0, f32 *, 0x110) = var_f4_2;
        fn_8004817C((void *) arg0);
    } else if (temp_f3_2 < var_f4_2) {
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x120) * lbl_80385B00)) + temp_f3_2);
        temp_f0_6 = M2C_FIELD(arg0, f32 *, 0x110);
        if (temp_f0_6 > var_f4_2) {

        } else {
            var_f4_2 = temp_f0_6;
        }
        M2C_FIELD(arg0, f32 *, 0x110) = var_f4_2;
        fn_80048190((void *) arg0);
    }
    var_f3 = lbl_80387930;
    M2C_FIELD(arg0, f32 *, 0x380) = (f32) ((lbl_803879B4 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x380));
    temp_f0_7 = M2C_FIELD(arg0, f32 *, 0x380);
    if (temp_f0_7 > var_f3) {

    } else {
        var_f3 = temp_f0_7;
    }
    M2C_FIELD(arg0, f32 *, 0x380) = var_f3;
    fn_8004A6E8(arg0, 0U, lbl_80385B00, lbl_803879B4);
}
