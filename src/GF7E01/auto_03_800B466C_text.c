#include "types.h"

extern void *lbl_80386118;

void fn_800B466C(void) {
    if ((void *) lbl_80386118 != NULL) {
        M2C_FIELD(lbl_80386118, s32 *, 0x388) = 0;
        M2C_FIELD(lbl_80386118, s32 *, 0x80) = -1;
    }
}
