#include "types.h"

extern s32 lbl_80386178;

s32 fn_800D35B8(void) {
    return lbl_80386178;
}

s32 fn_800D35C0(s32 arg0) {
    s32 temp_r0;

    temp_r0 = lbl_80386178;
    lbl_80386178 = arg0;
    return temp_r0;
}
