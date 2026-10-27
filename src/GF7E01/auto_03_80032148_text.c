#include "types.h"

void fn_80032148(void *arg0, void *arg1, void *arg2) {
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;

    temp_f5 = M2C_FIELD(arg1, f32 *, 8);
    temp_f7 = M2C_FIELD(arg2, f32 *, 4);
    temp_f3 = M2C_FIELD(arg1, f32 *, 0);
    temp_f2 = M2C_FIELD(arg2, f32 *, 8);
    temp_f4 = M2C_FIELD(arg1, f32 *, 4);
    temp_f6 = M2C_FIELD(arg2, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0) = (f32) ((temp_f4 * temp_f2) - (temp_f5 * temp_f7));
    M2C_FIELD(arg0, f32 *, 4) = (f32) ((temp_f5 * temp_f6) - (temp_f3 * temp_f2));
    M2C_FIELD(arg0, f32 *, 8) = (f32) ((temp_f3 * temp_f7) - (temp_f4 * temp_f6));
}
