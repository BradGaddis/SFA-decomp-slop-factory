#include "types.h"

void fn_80087A30(void *arg0) {
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f5;

    M2C_FIELD(arg0, s8 *, 0x10B) = 0;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x7C);
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x40) - M2C_FIELD(arg0, f32 *, 0x74);
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x3C) - M2C_FIELD(arg0, f32 *, 0x70);
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x44) - M2C_FIELD(arg0, f32 *, 0x78);
    if (((temp_f2_2 * temp_f2_2) + ((temp_f4 * temp_f4) + (temp_f5 * temp_f5))) > (temp_f2 * temp_f2)) {
        M2C_FIELD(arg0, s8 *, 0x10B) = 1;
    }
    M2C_FIELD(arg0, s8 *, 0x10A) = 0;
}
