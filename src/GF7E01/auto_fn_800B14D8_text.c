#include "types.h"

M2C_UNK fn_800C25B8(s32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;

void fn_800B14D8(void *arg0, s32 arg1, s32 arg2) {
    if ((u8) M2C_FIELD(arg0, u8 *, 0xF) != 0) {
        M2C_FIELD(arg0, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
        M2C_FIELD(arg0, u8 *, 0xF) = 0U;
    }
    if ((s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == arg2) {
        if ((s32) M2C_FIELD(arg0, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
            fn_800C25B8(arg1);
            M2C_FIELD(arg0, u8 *, 0xF) = (u8) (M2C_FIELD(arg0, u8 *, 0xF) + 1);
        }
        M2C_FIELD(arg0, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x10) = 0U;
}
