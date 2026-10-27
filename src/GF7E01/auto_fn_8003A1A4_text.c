#include "types.h"

f32 fn_8015EFD0(s32);
f32 fn_8015F068(s32);

void fn_8003A1A4(void *__restrict arg0, void *__restrict arg1, s32 arg2) {
    f32 temp_f1;
    f32 temp_f30;
    f32 temp_f29;
    f32 temp_f31;

    temp_f30 = M2C_FIELD(arg1, f32 *, 0);
    temp_f29 = M2C_FIELD(arg1, f32 *, 4);
    temp_f31 = fn_8015F068(arg2);
    temp_f1 = fn_8015EFD0(arg2);
    M2C_FIELD(arg0, f32 *, 0) = (f32) ((temp_f1 * temp_f30) - (temp_f31 * temp_f29));
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((temp_f31 * temp_f30) + (temp_f1 * temp_f29));
}
