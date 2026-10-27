#include "types.h"

M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
extern s32 lbl_80385C80;

s32 fn_8001CBE8(void) {
    u32 temp_r3;
    void *temp_r30;

    if ((u32) M2C_FIELD(&lbl_8029E460, u32 *, 0x88) >= 0x14U) {
        return -1;
    }
    temp_r30 = (void **)(lbl_80385C80 + (M2C_FIELD(&lbl_8029E460, u32 *, 0x88) * 0x1B4));
    memset(temp_r30, 0, 0x1B4);
    M2C_FIELD(temp_r30, s8 *, 0x10) = 0;
    M2C_FIELD(temp_r30, s8 *, 0x11) = 1;
    M2C_FIELD(temp_r30, s8 *, 0x15) = 1;
    M2C_FIELD(temp_r30, s8 *, 0x16) = 1;
    M2C_FIELD(temp_r30, s8 *, 0x17) = 1;
    M2C_FIELD(temp_r30, s8 *, 0x18) = 1;
    temp_r3 = M2C_FIELD(&lbl_8029E460, u32 *, 0x88) + 1;
    M2C_FIELD(&lbl_8029E460, u32 *, 0x88) = temp_r3;
    return temp_r3 - 1;
}
