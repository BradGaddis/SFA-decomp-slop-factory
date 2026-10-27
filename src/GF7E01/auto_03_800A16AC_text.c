#include "types.h"

extern s32 lbl_80386008;

s32 fn_800A16AC(void) {
    return lbl_80386008;
}

void fn_800A16B4(s32 arg0) {
    lbl_80386008 = arg0;
}
