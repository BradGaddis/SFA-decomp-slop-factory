#include "types.h"

extern u8 lbl_802A2B60[];
extern s32 lbl_803853A0;

void fn_80072A0C(void) {
    M2C_FIELD(&lbl_803853A0, s32 *, 4) = 0;
}

void fn_80072A1C(void) {
    lbl_803853A0 = 0;
    M2C_FIELD(&(*(M2C_UNK *)lbl_802A2B60), s32 *, 0x194) = 0;
}
