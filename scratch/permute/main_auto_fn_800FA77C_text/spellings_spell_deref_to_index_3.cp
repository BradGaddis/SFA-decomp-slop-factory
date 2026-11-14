#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" const f32 lbl_80389C00;
extern "C" f32 lbl_80389C04;

extern "C" u32 fn_800FA77C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, void *arg0, void *arg1, void *arg2, void arg3[0], void *arg4) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;

    temp_f6 = farg0 * farg0;
    temp_f3 = lbl_80389C00 - farg0;
    temp_f5 = temp_f3 * temp_f3;
    temp_f8 = temp_f5 * temp_f3;
    temp_f2 = lbl_80389C04 * temp_f3 * temp_f6;
    temp_f7 = lbl_80389C04 * temp_f5 * farg0;
    temp_f1 = temp_f6 * farg0;
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((temp_f1 * (f32) M2C_FIELD(arg4, s32 *, 0)) + (((f32) M2C_FIELD(arg3, s32 *, 0) * temp_f2) + ((temp_f8 * (f32) M2C_FIELD(arg1, s32 *, 0)) + ((f32) M2C_FIELD(arg2, s32 *, 0) * temp_f7))));
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((temp_f1 * (f32) M2C_FIELD(arg4, s32 *, 4)) + (((f32) M2C_FIELD(arg3, s32 *, 4) * temp_f2) + ((temp_f8 * (f32) M2C_FIELD(arg1, s32 *, 4)) + ((f32) M2C_FIELD(arg2, s32 *, 4) * temp_f7))));
    M2C_FIELD(arg0, s32 *, 8) = (s32) ((temp_f1 * (f32) M2C_FIELD(arg4, s32 *, 8)) + (((f32) M2C_FIELD(arg3, s32 *, 8) * temp_f2) + ((temp_f8 * (f32) M2C_FIELD(arg1, s32 *, 8)) + ((f32) M2C_FIELD(arg2, s32 *, 8) * temp_f7))));
    return (u32) arg0;
}
