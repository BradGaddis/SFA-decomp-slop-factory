#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

s32 fn_80123E80(void) {
    if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
        return M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C);
    }
    return -1;
}
