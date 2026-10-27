#include "types.h"

extern s32 lbl_80386BB0;

s32 ddh_cc_open(void) {
    if ((s32) lbl_80386BB0 != 0) {
        return -0x2715;
    }
    lbl_80386BB0 = 1;
    return 0;
}
