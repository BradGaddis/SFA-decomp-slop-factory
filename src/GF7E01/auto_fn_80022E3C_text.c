#include "types.h"

M2C_UNK fn_80022E80(s32, s32, s32, s32, M2C_UNK);   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

void fn_80022E3C(s32 arg0, s32 arg1, s32 arg2) {
    fn_80022E80(M2C_FIELD(&lbl_802A2B60, s32 *, 0x184), arg0, arg1, arg2, 1);
}
