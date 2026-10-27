#include "types.h"

extern void *lbl_80386070;
extern s8 lbl_80386078;

void fn_800B14A0(s32 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s32 *, 0x158) = arg0;
    }
}

void fn_800B14B4(s32 arg0) {
    if ((void *) lbl_80386070 != NULL) {
        M2C_FIELD(lbl_80386070, s32 *, 0x220) = arg0;
        lbl_80386078 = arg0 != 0;
    }
}
