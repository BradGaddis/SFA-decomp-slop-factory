#include "types.h"

extern f32 lbl_8038A894;

void fn_80125468(void *arg0) {
    void *temp_r5;

    temp_r5 = M2C_FIELD(arg0, void **, 0x100);
    if ((temp_r5 != NULL) && ((u32) M2C_FIELD(temp_r5, u32 *, 0) == (u32) M2C_FIELD(arg0, u32 *, 0x104))) {
        M2C_FIELD(temp_r5, f32 *, 0x15C) = (f32) lbl_8038A894;
    }
}
