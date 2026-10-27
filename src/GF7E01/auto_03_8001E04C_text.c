#include "types.h"

extern u8 lbl_802A2D20[];
extern f32 lbl_80386EE0;

void fn_8001E04C(void) {
    M2C_FIELD(&(*(M2C_UNK *)lbl_802A2D20), s16 *, 0x14) = 0;
    M2C_FIELD(&(*(M2C_UNK *)lbl_802A2D20), f32 *, 0x10) = (f32) lbl_80386EE0;
    M2C_FIELD(&(*(M2C_UNK *)lbl_802A2D20), s8 *, 2) = 0;
    M2C_FIELD(&(*(M2C_UNK *)lbl_802A2D20), s32 *, 0xA4) = (s32) (M2C_FIELD(&(*(M2C_UNK *)lbl_802A2D20), s32 *, 0xA4) + 1);
}

void fn_8001E078(void) {

}
