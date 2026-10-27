#include "types.h"

extern const f32 lbl_80387AF8;

void fn_8005E0BC(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0) = -1;
    M2C_FIELD(arg0, s8 *, 0x44) = 0;
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) lbl_80387AF8;
    M2C_FIELD(arg0, s8 *, 0x45) = 0;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_80387AF8;
    M2C_FIELD(arg0, s8 *, 0x46) = 0;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80387AF8;
    M2C_FIELD(arg0, s8 *, 0x47) = 0;
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) lbl_80387AF8;
}
