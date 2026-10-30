#include "types.h"

__declspec(section ".data") extern f32 lbl_12_rodata_870;

void fn_12_13C08(void *arg0) {
    s32 temp_r3;

    temp_r3 = M2C_FIELD(arg0, s32 *, 0x1F4);
    if (temp_r3 >= 0) {
        fn_80091020((u32) temp_r3, lbl_12_rodata_870);
        M2C_FIELD(arg0, s32 *, 0x1F4) = -1;
    }
}
