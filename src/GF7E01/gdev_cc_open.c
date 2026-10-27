#include "types.h"

extern s32 lbl_80386BB8;

s32 gdev_cc_open(void) {
    if ((s32) lbl_80386BB8 != 0) {
        return -0x2715;
    }
    lbl_80386BB8 = 1;
    return 0;
}
