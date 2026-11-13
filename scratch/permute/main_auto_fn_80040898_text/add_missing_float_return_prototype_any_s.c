#include "types.h"

extern const f32 lbl_80387544;

u32 fn_80040898(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f29;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f5;
    f32 var_f1;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r0;
    u32 temp_r29;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r3;
    u32 var_r3_2;

    var_r3 = arg0;
    temp_r29 = var_r3;
    if ((u32) M2C_FIELD(arg3, u32 *, 0) == 0U) {
        goto block_2;
    }
    M2C_FIELD(temp_r29, f32 *, 0) = (f32) M2C_FIELD(arg2, f32 *, 0);
    M2C_FIELD(temp_r29, f32 *, 4) = (f32) M2C_FIELD(arg2, f32 *, 4);
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) M2C_FIELD(arg2, f32 *, 8);
    M2C_FIELD(arg3, u32 *, 0) = 0U;
    return var_r3;
block_2:
    temp_r0 = M2C_FIELD(arg3, s32 *, 0x64);
    if (temp_r0 == 1) {
        goto block_9;
    }
    if (temp_r0 >= 1) {
        goto block_6;
    }
    if (temp_r0 >= 0) {
        goto block_8;
    }
    return var_r3;
block_6:
    if (temp_r0 >= 3) {
        goto block_20;
    }
    goto block_19;
block_8:
    temp_f30 = M2C_FIELD(arg2, f32 *, 4) - M2C_FIELD(arg1, f32 *, 4);
    temp_f29 = M2C_FIELD(arg2, f32 *, 8) - M2C_FIELD(arg1, f32 *, 8);
    temp_f31 = M2C_BITWISE(f32, fn_8003C370(M2C_FIELD(arg3, f32 *, 4), M2C_FIELD(arg3, f32 *, 0x1C), M2C_FIELD(arg3, f32 *, 0x34), M2C_FIELD(arg3, f32 *, 0x4C), M2C_FIELD(arg2, f32 *, 0) - M2C_FIELD(arg1, f32 *, 0)));
    temp_f30_2 = M2C_BITWISE(f32, fn_8003C370(M2C_FIELD(arg3, f32 *, 8), M2C_FIELD(arg3, f32 *, 0x20), M2C_FIELD(arg3, f32 *, 0x38), M2C_FIELD(arg3, f32 *, 0x50), temp_f30));
    temp_ret = fn_8003C370(M2C_FIELD(arg3, f32 *, 0xC), M2C_FIELD(arg3, f32 *, 0x24), M2C_FIELD(arg3, f32 *, 0x3C), M2C_FIELD(arg3, f32 *, 0x54), temp_f29);
    temp_f1 = M2C_BITWISE(f32, temp_ret);
    temp_r3 = temp_ret;
    M2C_FIELD(temp_r29, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) + temp_f31);
    M2C_FIELD(temp_r29, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) + temp_f30_2);
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) (M2C_FIELD(arg1, f32 *, 8) + temp_f1);
    return temp_r3;
block_9:
    temp_f5 = M2C_FIELD(arg2, f32 *, 0) - M2C_FIELD(arg1, f32 *, 0);
    temp_f29_2 = M2C_FIELD(arg2, f32 *, 4) - M2C_FIELD(arg1, f32 *, 4);
    temp_f28 = M2C_FIELD(arg2, f32 *, 8) - M2C_FIELD(arg1, f32 *, 8);
    if (!(temp_f5 < lbl_80387544)) {
        goto block_11;
    }
    var_f30 = M2C_BITWISE(f32, fn_8003C370(M2C_FIELD(arg3, f32 *, 0x10), M2C_FIELD(arg3, f32 *, 0x28), M2C_FIELD(arg3, f32 *, 0x40), M2C_FIELD(arg3, f32 *, 0x58), temp_f5));
    goto block_12;
block_11:
    var_f30 = M2C_BITWISE(f32, fn_8003C370(M2C_FIELD(arg3, f32 *, 4), M2C_FIELD(arg3, f32 *, 0x1C), M2C_FIELD(arg3, f32 *, 0x34), M2C_FIELD(arg3, f32 *, 0x4C), temp_f5));
block_12:
    if (!(temp_f29_2 < lbl_80387544)) {
        goto block_14;
    }
    var_f31 = M2C_BITWISE(f32, fn_8003C370(M2C_FIELD(arg3, f32 *, 0x14), M2C_FIELD(arg3, f32 *, 0x2C), M2C_FIELD(arg3, f32 *, 0x44), M2C_FIELD(arg3, f32 *, 0x5C), temp_f29_2));
    goto block_15;
block_14:
    var_f31 = M2C_BITWISE(f32, fn_8003C370(M2C_FIELD(arg3, f32 *, 8), M2C_FIELD(arg3, f32 *, 0x20), M2C_FIELD(arg3, f32 *, 0x38), M2C_FIELD(arg3, f32 *, 0x50), temp_f29_2));
block_15:
    if (!(temp_f28 < lbl_80387544)) {
        goto block_17;
    }
    /* add `extern f32 fn_8003C370(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_8003C370(M2C_FIELD(arg3, f32 *, 0x18), M2C_FIELD(arg3, f32 *, 0x30), M2C_FIELD(arg3, f32 *, 0x48), M2C_FIELD(arg3, f32 *, 0x60), temp_f28);
    var_f1 = M2C_BITWISE(f32, temp_ret_2);
    var_r3_2 = temp_ret_2;
    goto block_18;
block_17:
    temp_ret_3 = fn_8003C370(M2C_FIELD(arg3, f32 *, 0xC), M2C_FIELD(arg3, f32 *, 0x24), M2C_FIELD(arg3, f32 *, 0x3C), M2C_FIELD(arg3, f32 *, 0x54), temp_f28);
    var_f1 = M2C_BITWISE(f32, temp_ret_3);
    var_r3_2 = temp_ret_3;
block_18:
    M2C_FIELD(temp_r29, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) + var_f30);
    M2C_FIELD(temp_r29, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) + var_f31);
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) (M2C_FIELD(arg1, f32 *, 8) + var_f1);
    return var_r3_2;
block_19:
    sp8 = M2C_FIELD(arg2, f32 *, 0) - M2C_FIELD(arg1, f32 *, 0);
    spC = M2C_FIELD(arg2, f32 *, 4) - M2C_FIELD(arg1, f32 *, 4);
    temp_f1_2 = M2C_FIELD(arg2, f32 *, 8);
    sp10 = temp_f1_2 - M2C_FIELD(arg1, f32 *, 8);
    temp_f29_3 = M2C_BITWISE(f32, fn_8003C370(M2C_FIELD(arg3, f32 *, 4), M2C_FIELD(arg3, f32 *, 0x1C), M2C_FIELD(arg3, f32 *, 0x34), M2C_FIELD(arg3, f32 *, 0x4C), M2C_BITWISE(f32, fn_8015ECE4(temp_f1_2, farg1, farg2, farg3))));
    fn_8015E904(&sp8, &sp8);
    var_r3 = fn_8015E8DC(temp_f29_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(temp_r29, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) + sp8);
    M2C_FIELD(temp_r29, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) + spC);
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) (M2C_FIELD(arg1, f32 *, 8) + sp10);
block_20:
    return var_r3;
}
