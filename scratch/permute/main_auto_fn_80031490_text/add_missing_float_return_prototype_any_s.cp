#include "types.h"



extern "C" M2C_UNK fabs(f32);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8015F3B0(M2C_UNK);

extern "C" u32 fn_80031490(u32 *arg0, u32 *arg1, f32 farg0, f32 farg1, f32 farg2) {
    u32 temp_r3;

    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if ((farg0 + farg1) == farg2) {
        *arg0 = 0U;
        *arg1 = 0U;
        return -1U;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((f32) fabs(farg0 - farg1) == farg2) {
        *arg0 = 0U;
        *arg1 = 0x8000U;
        return -1U;
    }
    /* add `extern f32 fn_8015F3B0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8015F3B0((s32) arg0);
    *arg0 = temp_r3;
    *arg1 = fn_8015F3B0((s32) temp_r3);
    *arg1 = (u32) (u16) (*arg1 + 0x8000);
    return 0U;
}
