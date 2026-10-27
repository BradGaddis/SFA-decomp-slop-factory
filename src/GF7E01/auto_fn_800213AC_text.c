#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

u32 fn_800213AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK *var_r3;

    fn_80021438(arg0, arg1, arg2, arg3);
    var_r3 = &lbl_802A2B60;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) && ((s32) arg1 < 4)) {
        if ((s32) arg1 < 2) {
            return (u32) &lbl_802A2B60;
        }
        var_r3 = (int *)(fn_80021438(arg0, 1U, arg2, arg3));
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
