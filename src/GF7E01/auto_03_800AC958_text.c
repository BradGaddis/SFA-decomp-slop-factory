#include "types.h"

extern void *lbl_80386070;

void fn_800AC958(s32 arg0) {
    M2C_FIELD(lbl_80386070, s32 *, 0xA4) = arg0;
}
