#include "types.h"

extern u8 lbl_802B2980[];

void fn_8003B25C(s32 arg0, s32 arg1) {
    M2C_FIELD(&(*(M2C_UNK *)lbl_802B2980), s32 *, 0x10) = arg0;
    M2C_FIELD(&(*(M2C_UNK *)lbl_802B2980), s32 *, 4) = arg0;
    M2C_FIELD(&(*(M2C_UNK *)lbl_802B2980), s32 *, 8) = arg1;
}
