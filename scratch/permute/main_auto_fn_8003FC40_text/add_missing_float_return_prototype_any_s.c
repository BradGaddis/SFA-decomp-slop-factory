#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387540;
extern const f32 lbl_80387544;
extern f32 lbl_80387560;
extern f32 lbl_80387594;
extern f32 lbl_80387598;
extern f32 lbl_8038759C;
extern f32 lbl_803875A0;
extern f32 lbl_803875A4;
extern f32 lbl_803875A8;
extern f32 lbl_803875AC;
extern f32 lbl_803875B0;
extern f32 lbl_803875B4;
extern f32 lbl_803875B8;
extern f32 lbl_803875BC;

u32 fn_8003FC40(u32 arg0, u32 arg1, u32 arg2) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    u32 temp_r29;
    f32 temp_f2_3;
    u32 temp_ret_9;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f31;
    f32 var_f3;
    s32 temp_r3_2;
    s32 temp_ret;
    f32 temp_f2_2;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_ret_10;
    u32 temp_ret_11;
    u32 temp_ret_12;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    f32 temp_f2_4;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r4;

    var_r3 = arg0;
    *((s32 *) &temp_r29) = var_r3;
    M2C_FIELD(arg2, f32 *, 0x28) = (f32) (M2C_FIELD(arg2, f32 *, 0x28) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg2, f32 *, 0x28) == lbl_80387544) {
        M2C_FIELD(arg2, f32 *, 0x1C) = (f32) M2C_FIELD(arg2, f32 *, 0x14);
        M2C_FIELD(arg2, f32 *, 0x20) = (f32) M2C_FIELD(arg2, f32 *, 0x18);
        M2C_FIELD(arg2, f32 *, 0x18) = (f32) lbl_80387544;
        M2C_FIELD(arg2, f32 *, 0x14) = (f32) lbl_80387544;
        temp_ret = fn_8003C9A4(0x3000, 0xD000);
        temp_r3_2 = temp_ret;
        M2C_FIELD(arg2, u32 *, 0x2C) = (u32) (M2C_FIELD(arg2, u32 *, 0x2C) + temp_r3_2);
        M2C_FIELD(arg2, u32 *, 0x2C) = (u32) (u16) M2C_FIELD(arg2, u32 *, 0x2C);
        M2C_FIELD(arg2, f32 *, 0x30) = (f32) (M2C_FIELD(arg2, f32 *, 0x30) - lbl_80387540);
        if (M2C_FIELD(arg2, f32 *, 0x30) < lbl_80387544) {
            /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_801F6038((s32) (s16) (M2C_FIELD(arg2, s16 *, 0x38) - M2C_FIELD(arg1, s32 *, 0)), (s32) (u32) (u64) temp_ret);
            var_r3_2 = temp_ret_2;
            if (((s32) var_r3_2 < 0x32) && (var_r3_2 = fn_801F6038((s32) (s16) (M2C_FIELD(arg2, s16 *, 0x3A) - M2C_FIELD(arg1, u32 *, 4)), (s32) (u32) (u64) temp_ret_2), (((s32) var_r3_2 < 0x32) != 0))) {
                temp_ret_3 = fn_8003C92C(var_r3_2, lbl_80387544, lbl_80387594);
                var_f31 = M2C_BITWISE(f32, temp_ret_3);
                temp_ret_4 = fn_8003C92C(temp_ret_3, lbl_80387598, lbl_80387560);
                M2C_FIELD(arg2, f32 *, 0x28) = M2C_BITWISE(f32, temp_ret_4);
                temp_ret_5 = fn_8003C92C(temp_ret_4, lbl_80387544, lbl_8038759C);
                var_f1 = M2C_BITWISE(f32, temp_ret_5);
                var_r4 = (u32) (u64) temp_ret_5;
                M2C_FIELD(arg2, f32 *, 0x30) = (f32) (lbl_80385B00 * var_f1);
            } else {
                temp_ret_6 = fn_8003C92C(var_r3_2, lbl_803875A0, lbl_803875A4);
                temp_r3_3 = temp_ret_6;
                temp_f2 = M2C_BITWISE(f32, temp_ret_6);
                M2C_FIELD(arg2, f32 *, 0x28) = (f32) lbl_803875A8;
                var_f31 = temp_f2;
                temp_ret_7 = fn_8003C92C(temp_r3_3, lbl_80387544, lbl_803875AC);
                var_f1 = M2C_BITWISE(f32, temp_ret_7);
                var_r4 = (u32) (u64) temp_ret_7;
                M2C_FIELD(arg2, f32 *, 0x30) = (f32) (lbl_80385B00 * var_f1);
            }
        } else {
            temp_ret_8 = fn_8003C92C((u32) temp_r3_2, lbl_80387544, lbl_80387594);
            var_f31 = M2C_BITWISE(f32, temp_ret_8);
            temp_ret_9 = fn_8003C92C(temp_ret_8, lbl_80387598, lbl_80387560);
            var_f1 = M2C_BITWISE(f32, temp_ret_9);
            var_r4 = (u32) (u64) temp_ret_9;
            M2C_FIELD(arg2, f32 *, 0x28) = var_f1;
        }
        temp_ret_10 = fn_8015F068(M2C_FIELD(arg2, u32 *, 0x2C), var_r4, var_f1);
        temp_f1 = M2C_BITWISE(f32, temp_ret_10);
        M2C_FIELD(arg2, f32 *, 4) = (f32) (var_f31 * temp_f1);
        temp_ret_11 = fn_8015EFD0(M2C_FIELD(arg2, u32 *, 0x2C), (u32) (u64) temp_ret_10, temp_f1);
        var_r3 = temp_ret_11;
        M2C_FIELD(arg2, f32 *, 8) = (f32) (var_f31 * M2C_BITWISE(f32, temp_ret_11));
        M2C_FIELD(arg2, f32 *, 0x24) = (f32) lbl_80387544;
    }
    var_f3 = lbl_80387540;
    M2C_FIELD(arg2, f32 *, 0x24) = (f32) ((lbl_803875B0 * lbl_80385B00) + M2C_FIELD(arg2, f32 *, 0x24));
    temp_f0 = M2C_FIELD(arg2, f32 *, 0x24);
    if (temp_f0 > var_f3) {

    } else {
        var_f3 = temp_f0;
    }
    M2C_FIELD(arg2, f32 *, 0x24) = var_f3;
    temp_ret_12 = fn_8003C92C(var_r3, lbl_803875A0, lbl_803875B4);
    M2C_FIELD(arg2, f32 *, 0x14) = (f32) (M2C_FIELD(arg2, f32 *, 0x24) * ((M2C_FIELD(arg2, f32 *, 4) - M2C_FIELD(arg2, f32 *, 0xC)) * M2C_BITWISE(f32, temp_ret_12)));
    M2C_FIELD(arg2, f32 *, 0x18) = (f32) (M2C_FIELD(arg2, f32 *, 0x24) * ((M2C_FIELD(arg2, f32 *, 8) - M2C_FIELD(arg2, f32 *, 0x10)) * M2C_BITWISE(f32, fn_8003C92C(temp_ret_12, lbl_803875A0, lbl_803875B4))));
    temp_f2_2 = M2C_FIELD(arg2, f32 *, 0x1C);
    M2C_FIELD(arg2, f32 *, 0x1C) = (f32) -((lbl_803875B8 * temp_f2_2 * lbl_80385B00) - temp_f2_2);
    temp_f2_3 = M2C_FIELD(arg2, f32 *, 0x20);
    M2C_FIELD(arg2, f32 *, 0x20) = (f32) -((lbl_803875B8 * temp_f2_3 * lbl_80385B00) - temp_f2_3);
    M2C_FIELD(arg2, f32 *, 0xC) = (f32) ((lbl_80385B00 * (M2C_FIELD(arg2, f32 *, 0x14) + M2C_FIELD(arg2, f32 *, 0x1C))) + M2C_FIELD(arg2, f32 *, 0xC));
    M2C_FIELD(arg2, f32 *, 0x10) = (f32) ((lbl_80385B00 * (M2C_FIELD(arg2, f32 *, 0x18) + M2C_FIELD(arg2, f32 *, 0x20))) + M2C_FIELD(arg2, f32 *, 0x10));
    if ((u32) M2C_FIELD(arg2, u32 *, 0) != 0U) {
        M2C_FIELD(arg2, f32 *, 0x34) = (f32) (M2C_FIELD(arg2, f32 *, 0x34) + lbl_803875B4);
    } else {
        M2C_FIELD(arg2, f32 *, 0x34) = (f32) (M2C_FIELD(arg2, f32 *, 0x34) - lbl_803875B4);
    }
    var_f1_2 = lbl_80387544;
    temp_f2_4 = M2C_FIELD(arg2, f32 *, 0x34);
    if (temp_f2_4 < var_f1_2) {

    } else {
        var_f1_2 = temp_f2_4;
    }
    var_f0 = lbl_80387540;
    if (var_f1_2 > var_f0) {

    } else {
        var_f0 = lbl_80387544;
        if (var_f0 > temp_f2_4) {

        } else {
            var_f0 = temp_f2_4;
        }
    }
    M2C_FIELD(arg2, f32 *, 0x34) = var_f0;
    temp_f1_2 = M2C_BITWISE(f32, fn_8003C180(1U, lbl_80387544, lbl_80387540, M2C_FIELD(arg2, f32 *, 0x34)));
    M2C_FIELD(arg2, s16 *, 0x38) = (s16) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg2, s16 *, 0x3A) = (s16) M2C_FIELD(arg1, u32 *, 4);
    M2C_FIELD(temp_r29, s32 *, 0) = (s32) (M2C_FIELD(arg1, s32 *, 0) + (s32) (lbl_803875BC * (M2C_FIELD(arg2, f32 *, 0xC) * temp_f1_2)));
    temp_r3 = M2C_FIELD(arg1, u32 *, 4);
    M2C_FIELD(temp_r29, s32 *, 4) = (s32) (temp_r3 + (s32) (lbl_803875BC * (M2C_FIELD(arg2, f32 *, 0x10) * temp_f1_2)));
    return temp_r3;
}
