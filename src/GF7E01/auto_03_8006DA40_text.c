#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_80385DF4;
extern f32 lbl_80387DE8;
extern f32 lbl_80387DEC;

void fn_8006DA40(void) {
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        M2C_FIELD(&lbl_80385DF4, f32 *, 0) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_80385DF4, f32 *, 4) = (f32) lbl_80387DE8;
    }
}
