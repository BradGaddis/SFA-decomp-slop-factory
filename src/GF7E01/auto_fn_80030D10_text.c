#include "types.h"

f32 fn_8015EFD0(s32);
f32 fn_8015F068(s32);

void fn_80030D10(void *arg0, s16 arg1, s16 arg2, f32 farg0) {
    f32 temp_f31;
    s32 n;
    s32 a2;
    a2 = arg2;
    temp_f31 = farg0 * fn_8015EFD0(a2);
    n = -(s16) arg1;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f31 * fn_8015F068(n));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f31 * fn_8015EFD0(n));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (farg0 * fn_8015F068(a2));
}
