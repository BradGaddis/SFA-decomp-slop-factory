#include "types.h"

s32 fn_80200334();                                  /* extern */
s32 fn_802002A8(void *, s32);                        /* extern */
void fn_801EEA4C(void *, void *, s32);               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80384CA0;

u32 gdev_cc_peek(u32 arg0) {
    u8 sp8[0x4F4];
    s32 temp_r3;

    temp_r3 = fn_80200334();
    if (temp_r3 <= 0) {
        return 0U;
    }
    if (fn_802002A8(sp8, temp_r3) == 0) {
        fn_801EEA4C(&lbl_80384CA0, sp8, temp_r3);
    } else {
        return -0x2719U;
    }
    return (u32) temp_r3;
}
