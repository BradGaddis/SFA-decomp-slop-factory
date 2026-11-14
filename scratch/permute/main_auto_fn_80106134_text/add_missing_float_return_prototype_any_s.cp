#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003BD40(M2C_UNK, M2C_UNK, M2C_UNK, f32);
extern "C" M2C_UNK fn_800FA77C(f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" const f32 lbl_80389F64;

extern "C" u32 fn_80106134(u32 arg0) {
    f32 var_f31;
    s32 temp_r0_10;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r8;
    u8 temp_r0;
    u8 temp_r0_4;
    u8 temp_r7;
    u8 var_r3;
    u32 b0;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r6;

    u32 saved_reg_f31;
    var_f31 = saved_reg_f31;
    M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
    fn_800FA77C(M2C_FIELD(arg0, f32 *, 0x1D0), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_r7 = M2C_FIELD(arg0, u8 *, 0x22C);
    var_r3 = M2C_FIELD(arg0, u8 *, 0x22E);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0xE8);
    temp_r5 = (int) ((void *) ((s8) var_r3 << 5));
    temp_r6 = (void *) (temp_r5 + temp_r4);
    switch ((s8) temp_r7) {                         /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        break;
    case 1:                                         /* switch 1 */
        var_r3 = (u8) M2C_FIELD(arg0, s32 *, 0x1C0);
        if ((s32) var_r3 == (s32) M2C_FIELD(temp_r6, s32 *, 0)) {
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x1D0) == M2C_FIELD(temp_r6, f32 *, 4)) {
                M2C_FIELD(arg0, u8 *, 0x22C) = 2U;
                M2C_FIELD(arg0, s32 *, 0x230) = 0;
                temp_r0 = M2C_FIELD(arg0, u8 *, 0x22C);
                var_r3 = (unsigned char) ((void *) ((s8) M2C_FIELD(arg0, u8 *, 0x22E) << 5));
                temp_r4_2 = (void *) (M2C_FIELD(arg0, s32 *, 0xE8) + var_r3);
                switch ((s8) temp_r0) {             /* switch 2; irregular */
                case 2:                             /* switch 2 */
                    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x1C0);
                    var_r3 = (u8) M2C_FIELD(temp_r4_2, s32 *, 8);
                    if (temp_r0_2 == (s32) var_r3) {
                        M2C_FIELD(arg0, f32 *, 0x234) = (f32) (M2C_FIELD(temp_r4_2, f32 *, 0xC) - M2C_FIELD(temp_r4_2, f32 *, 4));
                    } else {
                        var_r3 = (var_r3 - temp_r0_2) - 1;
                        M2C_FIELD(arg0, f32 *, 0x234) = (f32) (M2C_FIELD(temp_r4_2, f32 *, 0xC) + ((lbl_80389F64 - M2C_FIELD(temp_r4_2, f32 *, 4)) + (f32) var_r3));
                    }
                    break;
                case 3:                             /* switch 2 */
                    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x1C0);
                    var_r3 = (u8) M2C_FIELD(temp_r4_2, s32 *, 0x10);
                    if (temp_r0_3 == (s32) var_r3) {
                        M2C_FIELD(arg0, f32 *, 0x234) = (f32) (M2C_FIELD(temp_r4_2, f32 *, 0x14) - M2C_FIELD(temp_r4_2, f32 *, 0xC));
                    } else {
                        var_r3 = (var_r3 - temp_r0_3) - 1;
                        M2C_FIELD(arg0, f32 *, 0x234) = (f32) (M2C_FIELD(temp_r4_2, f32 *, 0x14) + ((lbl_80389F64 - M2C_FIELD(temp_r4_2, f32 *, 0xC)) + (f32) var_r3));
                    }
                    break;
                }
            }
        }
        break;
    case 2:                                         /* switch 1 */
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x1C0);
        if ((temp_r3 == (s32) M2C_FIELD(temp_r6, s32 *, 8)) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((M2C_FIELD(arg0, f32 *, 0x1D0) == M2C_FIELD(temp_r6, f32 *, 0xC)) != 0))) {
            M2C_FIELD(arg0, u8 *, 0x22C) = 3U;
            temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x22C);
            var_r3 = (unsigned char) ((void *) ((s8) M2C_FIELD(arg0, u8 *, 0x22E) << 5));
            temp_r4_3 = (void *) (M2C_FIELD(arg0, s32 *, 0xE8) + var_r3);
            switch ((s8) temp_r0_4) {               /* switch 3; irregular */
            case 2:                                 /* switch 3 */
                temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x1C0);
                var_r3 = (u8) M2C_FIELD(temp_r4_3, s32 *, 8);
                if (temp_r0_5 == (s32) var_r3) {
                    M2C_FIELD(arg0, f32 *, 0x234) = (f32) (M2C_FIELD(temp_r4_3, f32 *, 0xC) - M2C_FIELD(temp_r4_3, f32 *, 4));
                } else {
                    var_r3 = (var_r3 - temp_r0_5) - 1;
                    M2C_FIELD(arg0, f32 *, 0x234) = (f32) (M2C_FIELD(temp_r4_3, f32 *, 0xC) + ((lbl_80389F64 - M2C_FIELD(temp_r4_3, f32 *, 4)) + (f32) var_r3));
                }
                break;
            case 3:                                 /* switch 3 */
                temp_r0_6 = M2C_FIELD(arg0, s32 *, 0x1C0);
                var_r3 = (u8) M2C_FIELD(temp_r4_3, s32 *, 0x10);
                if (temp_r0_6 == (s32) var_r3) {
                    M2C_FIELD(arg0, f32 *, 0x234) = (f32) (M2C_FIELD(temp_r4_3, f32 *, 0x14) - M2C_FIELD(temp_r4_3, f32 *, 0xC));
                } else {
                    var_r3 = (var_r3 - temp_r0_6) - 1;
                    M2C_FIELD(arg0, f32 *, 0x234) = (f32) (M2C_FIELD(temp_r4_3, f32 *, 0x14) + ((lbl_80389F64 - M2C_FIELD(temp_r4_3, f32 *, 0xC)) + (f32) var_r3));
                }
                break;
            }
        } else {
            temp_r4_4 = (void *) (temp_r4 + temp_r5);
            switch ((s8) temp_r7) {                 /* switch 4; irregular */
            case 2:                                 /* switch 4 */
                temp_r0_7 = M2C_FIELD(temp_r4_4, s32 *, 0);
                if (temp_r3 == temp_r0_7) {
                    var_f31 = M2C_FIELD(arg0, f32 *, 0x1D0) - M2C_FIELD(temp_r4_4, f32 *, 4);
                } else {
                    var_f31 = M2C_FIELD(arg0, f32 *, 0x1D0) + ((lbl_80389F64 - M2C_FIELD(temp_r4_4, f32 *, 4)) + (f32) ((temp_r3 - temp_r0_7) - 1));
                }
                break;
            case 3:                                 /* switch 4 */
                temp_r0_8 = M2C_FIELD(temp_r4_4, s32 *, 8);
                if (temp_r3 == temp_r0_8) {
                    var_f31 = M2C_FIELD(arg0, f32 *, 0x1D0) - M2C_FIELD(temp_r4_4, f32 *, 0xC);
                } else {
                    var_f31 = M2C_FIELD(arg0, f32 *, 0x1D0) + ((lbl_80389F64 - M2C_FIELD(temp_r4_4, f32 *, 0xC)) + (f32) ((temp_r3 - temp_r0_8) - 1));
                }
                break;
            }
            var_r3 = fn_8003BD40(0U, (u32) M2C_FIELD(temp_r6, s16 *, 0x18), 1U, (lbl_80389F64 / M2C_FIELD(arg0, f32 *, 0x234)) * var_f31);
            M2C_FIELD(arg0, s32 *, 0x230) = (s32) var_r3;
        }
        break;
    case 3:                                         /* switch 1 */
        temp_r8 = M2C_FIELD(arg0, s32 *, 0x1C0);
        if ((temp_r8 == (s32) M2C_FIELD(temp_r6, s32 *, 0x10)) && (M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), ((M2C_FIELD(arg0, f32 *, 0x1D0) == M2C_FIELD(temp_r6, f32 *, 0x14)) != 0))) {
            M2C_FIELD(arg0, u8 *, 0x22E) = (u8) (var_r3 + 1);
            var_r3 = (u8) (s8) M2C_FIELD(arg0, u8 *, 0x22E);
            if ((s32) var_r3 >= (s8) M2C_FIELD(arg0, u8 *, 0x22D)) {
                M2C_FIELD(arg0, u8 *, 0x22C) = 0U;
            } else {
                M2C_FIELD(arg0, u8 *, 0x22C) = 1U;
            }
            M2C_FIELD(arg0, s32 *, 0x230) = 0;
        } else {
            temp_r4_5 = (void *) (temp_r4 + temp_r5);
            switch ((s8) temp_r7) {                 /* switch 5; irregular */
            case 2:                                 /* switch 5 */
                temp_r0_9 = M2C_FIELD(temp_r4_5, s32 *, 0);
                if (temp_r8 == temp_r0_9) {
                    var_f31 = M2C_FIELD(arg0, f32 *, 0x1D0) - M2C_FIELD(temp_r4_5, f32 *, 4);
                } else {
                    var_f31 = M2C_FIELD(arg0, f32 *, 0x1D0) + ((lbl_80389F64 - M2C_FIELD(temp_r4_5, f32 *, 4)) + (f32) ((temp_r8 - temp_r0_9) - 1));
                }
                break;
            case 3:                                 /* switch 5 */
                temp_r0_10 = M2C_FIELD(temp_r4_5, s32 *, 8);
                if (temp_r8 == temp_r0_10) {
                    var_f31 = M2C_FIELD(arg0, f32 *, 0x1D0) - M2C_FIELD(temp_r4_5, f32 *, 0xC);
                } else {
                    var_f31 = M2C_FIELD(arg0, f32 *, 0x1D0) + ((lbl_80389F64 - M2C_FIELD(temp_r4_5, f32 *, 0xC)) + (f32) ((temp_r8 - temp_r0_10) - 1));
                }
                break;
            }
            /* add `extern f32 fn_8003BD40(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3 = fn_8003BD40((u32) M2C_FIELD(temp_r6, s16 *, 0x18), 0U, 1U, (lbl_80389F64 / M2C_FIELD(arg0, f32 *, 0x234)) * var_f31);
            M2C_FIELD(arg0, s32 *, 0x230) = (s32) var_r3;
        }
        break;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x22C) != 0) {
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x230);
    }
    return (u32) var_r3;
}
