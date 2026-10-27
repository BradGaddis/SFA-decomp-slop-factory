#include "types.h"

extern void *lbl_80385B98;

s32 fn_8001197C(void) {
    if ((void *) lbl_80385B98 != NULL) {
        return M2C_FIELD(lbl_80385B98, s32 *, 0x80);
    }
    return 0;
}

void *fn_80011998(void) {
    return lbl_80385B98;
}
