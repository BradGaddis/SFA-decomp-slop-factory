#include "types.h"

M2C_UNK fn_80177F38(void *, s32, f32, f32, f32);    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029C5E0;
extern s32 lbl_80385C3C;

void fn_80019B90(void) {
    s32 temp_r0;
    s32 temp_r4;
    void *temp_r3;

    if ((s32) lbl_80385C3C > 0) {
        temp_r0 = lbl_80385C3C - 1;
        temp_r4 = temp_r0 * 0xC;
        lbl_80385C3C = temp_r0;
        temp_r3 = (u8 *)&lbl_8029C5E0 + temp_r4;
        fn_80177F38(temp_r3, temp_r4, M2C_FIELD(temp_r3, f32 *, 0), M2C_FIELD(temp_r3, f32 *, 4), M2C_FIELD(temp_r3, f32 *, 8));
    }
}
