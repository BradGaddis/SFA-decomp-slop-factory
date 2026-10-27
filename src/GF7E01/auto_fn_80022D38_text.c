#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

u32 fn_80022D38(u32 arg0, u32 arg1) {
    if (((void *) M2C_FIELD(&lbl_802A2B60, void **, 0x184) != NULL) && ((u16) M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x184), u16 *, 8) >= 0x10U)) {
        return 0U;
    }
    if ((((s32) (u8) arg1 >= 0x1B) || ((s32) (u8) arg1 < 0x17)) && ((void *) M2C_FIELD(&lbl_802A2B60, void **, 0x184) != NULL) && ((u16) M2C_FIELD(M2C_FIELD(&lbl_802A2B60, void **, 0x184), u16 *, 8) >= 0x40U)) {
        return 0U;
    }
    return fn_80022E80((u32) M2C_FIELD(&lbl_802A2B60, void **, 0x184), arg0, arg1, -1U, 1U);
}
