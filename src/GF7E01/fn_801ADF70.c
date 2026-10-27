#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_803657A0;

void fn_801ADF70(s32 arg0, s32 arg1) {
    M2C_FIELD(&lbl_803657A0, s32 *, 8) = arg0;
    M2C_FIELD(&lbl_803657A0, s32 *, 0xC) = arg1;
}
