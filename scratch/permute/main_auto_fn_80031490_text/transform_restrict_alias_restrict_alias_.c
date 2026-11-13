#include "types.h"

u32 fn_80031490(u32 * __restrict arg0, u32 * __restrict arg1, f32 farg0, f32 farg1, f32 farg2) {
    u32 *self = arg0;
    u32 temp_r3;

    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if ((farg0 + farg1) == farg2) {
        *self = 0U;
        *arg1 = 0U;
        return -1U;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((f32) fabs(farg0 - farg1) == farg2) {
        *self = 0U;
        *arg1 = 0x8000U;
        return -1U;
    }
    temp_r3 = fn_8015F3B0((s32) self);
    *self = temp_r3;
    *arg1 = fn_8015F3B0((s32) temp_r3);
    *arg1 = (u32) (u16) (*arg1 + 0x8000);
    return 0U;
}
