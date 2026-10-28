#include "types.h"

extern u32 lbl_803869D0;
extern s32 lbl_803869D4;

void fn_80174A28(u32 arg0) {
    M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) + lbl_803869D4);
    M2C_FIELD(arg0, u16 *, 0xC) = (u16) (M2C_FIELD(arg0, u16 *, 0xC) + lbl_803869D0);
    fn_80140A38(arg0);
    M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) - lbl_803869D4);
    M2C_FIELD(arg0, u16 *, 0xC) = (u16) (M2C_FIELD(arg0, u16 *, 0xC) - lbl_803869D0);

}
