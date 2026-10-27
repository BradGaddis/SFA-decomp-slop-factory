#include "types.h"

extern u8 *lbl_803862E8;

void fn_800FCD0C(s32 arg0) {
    if ((void *) lbl_803862E8 != NULL) {
        M2C_FIELD(lbl_803862E8, s32 *, 0x214) = arg0;
    }
}

void fn_800FCD20(s32 arg0, s8 arg1) {
    if (lbl_803862E8 == NULL) {
        return;
    }
    if (arg0 < 0 || arg0 >= 4) {
        return;
    }
    lbl_803862E8[(arg0 * 0x70) + 0xA8] = arg1;
}
