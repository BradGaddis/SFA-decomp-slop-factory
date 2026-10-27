#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern u32 lbl_803863F8;

u8 fn_80110714(u8 arg0) {
    if ((u32) lbl_803863F8 == 0U) {
        return 0U;
    }
    if (arg0 >= 8U) {
        return 0U;
    }
    return M2C_FIELD(((u8 *)&lbl_802A2D20 + ((arg0 * 0x10) & 0xFF0)), u8 *, 0x26);
}

u8 fn_80110754(u8 arg0) {
    if (arg0 >= 8U) {
        return 0U;
    }
    return M2C_FIELD(((u8 *)&lbl_802A2D20 + ((arg0 * 0x10) & 0xFF0)), u8 *, 0x25);
}

u8 fn_80110780(u8 arg0) {
    if (arg0 >= 8U) {
        return 0U;
    }
    return M2C_FIELD(((u8 *)&lbl_802A2D20 + ((arg0 * 0x10) & 0xFF0)), u8 *, 0x24);
}

void fn_801107AC(u8 arg0, s16 *arg1) {
    if (arg0 < 8U) {
        M2C_FIELD(((u8 *)&lbl_802A2D20 + ((arg0 * 0x10) & 0xFF0)), s16 *, 0x28) = (s16) *arg1;
    }
}
