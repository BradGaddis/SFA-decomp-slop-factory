#include "types.h"

extern s8 lbl_80385EB0;
extern s8 lbl_80385EB1;

void fn_80078B64(void) {
    lbl_80385EB0 = 0;
    lbl_80385EB1 = 0;
}

s32 fn_80078B74(void *arg0) {
    if ((u32) (M2C_FIELD(arg0, s32 *, 0) + 0x10000) == 0xFFFF) {
        return -1;
    }
    M2C_FIELD(arg0, s8 *, 0x1FE) = 1;
    return 0;
}
