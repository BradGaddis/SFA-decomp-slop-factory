#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u32 fn_8015F068(...);

extern "C" const f32 lbl_803874A8;
extern "C" f32 lbl_803874AC;
extern "C" const f32 lbl_803874B0;
extern "C" f32 lbl_803874B4;

extern "C" void fn_8003B5A8(void *arg0, u32 arg1, void *arg2, u32 arg3, f32 farg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;

    var_f1 = farg0;
    switch (arg3) {
        break;
    case 1:
        var_f1 = (lbl_803874A8 * M2C_BITWISE(f32, fn_8015F068((u32) (s32) ((lbl_803874AC * var_f1) - lbl_803874B0), arg1, var_f1))) + lbl_803874A8;
        break;
    case 2:
        var_f1 = M2C_BITWISE(f32, fn_8015F068((u32) (s32) (lbl_803874B0 * var_f1), arg1, var_f1));
        break;
    case 3:
        if (var_f1 > lbl_803874A8) {
            temp_f1 = lbl_803874B4 - M2C_BITWISE(f32, fn_8015F068((u32) (s32) ((lbl_803874AC * var_f1) - lbl_803874B0), arg1, var_f1));
            var_f1_2 = -((temp_f1 * temp_f1) - lbl_803874B4);
        } else {
            temp_f1_2 = lbl_803874B4 + M2C_BITWISE(f32, fn_8015F068((u32) (s32) ((lbl_803874AC * var_f1) - lbl_803874B0), arg1, var_f1));
            var_f1_2 = (temp_f1_2 * temp_f1_2) - lbl_803874B4;
        }
        var_f1 = (lbl_803874A8 * var_f1_2) + lbl_803874A8;
        break;
    case 4:
        temp_f1_3 = lbl_803874B4 - M2C_BITWISE(f32, fn_8015F068((u32) (s32) (lbl_803874B0 * var_f1), arg1, var_f1));
        var_f1 = -((temp_f1_3 * temp_f1_3) - lbl_803874B4);
        break;
    case 5:
        if (var_f1 > lbl_803874A8) {
            temp_f1_4 = lbl_803874B4 - M2C_BITWISE(f32, fn_8015F068((u32) (s32) ((lbl_803874AC * var_f1) - lbl_803874B0), arg1, var_f1));
            var_f1_3 = -((temp_f1_4 * (temp_f1_4 * temp_f1_4)) - lbl_803874B4);
        } else {
            temp_f1_5 = lbl_803874B4 + M2C_BITWISE(f32, fn_8015F068((u32) (s32) ((lbl_803874AC * var_f1) - lbl_803874B0), arg1, var_f1));
            var_f1_3 = (temp_f1_5 * (temp_f1_5 * temp_f1_5)) - lbl_803874B4;
        }
        var_f1 = (lbl_803874A8 * var_f1_3) + lbl_803874A8;
        break;
    case 6:
        temp_f1_6 = lbl_803874B4 - M2C_BITWISE(f32, fn_8015F068((u32) (s32) (lbl_803874B0 * var_f1), arg1, var_f1));
        var_f1 = -((temp_f1_6 * (temp_f1_6 * temp_f1_6)) - lbl_803874B4);
        break;
    default:
        var_f1 = lbl_803874B4;
        break;
    }
    temp_r5 = M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((var_f1 * (f32) ((u16) ((M2C_FIELD(arg2, s32 *, 0) - temp_r5) + 0x8000) - 0x8000)) + (f32) temp_r5);
    temp_r4 = M2C_FIELD(arg1, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((var_f1 * (f32) ((u16) ((M2C_FIELD(arg2, s32 *, 4) - temp_r4) + 0x8000) - 0x8000)) + (f32) temp_r4);
    temp_r4_2 = M2C_FIELD(arg1, s32 *, 8);
    M2C_FIELD(arg0, s32 *, 8) = (s32) ((var_f1 * (f32) ((u16) ((M2C_FIELD(arg2, s32 *, 8) - temp_r4_2) + 0x8000) - 0x8000)) + (f32) temp_r4_2);
}
