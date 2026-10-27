#include "types.h"

extern f32 lbl_80385B08;

void fn_8004817C(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B4) - lbl_80385B08);
}

void fn_80048190(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B4) + lbl_80385B08);
}
