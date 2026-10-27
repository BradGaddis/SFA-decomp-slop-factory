#include "types.h"

extern u8 *lbl_80386358;

void *fn_80104F50(s32 arg0) {
    s32 *p;

    p = (s32 *) lbl_80386358;
    return lbl_80386358 + p[arg0 + 2];
}

void *fn_80104F68(void) {
    return lbl_80386358 + M2C_FIELD(lbl_80386358, s32 *, 4);
}

s32 fn_80104F78(void) {
    return M2C_FIELD(lbl_80386358, s32 *, 0x30);
}
