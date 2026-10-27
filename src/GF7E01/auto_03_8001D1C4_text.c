#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;

s32 fn_8001D1C4(void) {
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 6U) && ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0)) {
        return 1;
    }
    return 0;
}
