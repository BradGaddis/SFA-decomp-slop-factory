#include "types.h"

extern void *lbl_80386420;

u32 *fn_80114BC0(void) {
    u32 *temp_r3;

    if (((void *) lbl_80386420 == NULL) || (temp_r3 = M2C_FIELD(lbl_80386420, u32 **, 0x2C0), (((u32) *temp_r3 == (u32) M2C_FIELD(lbl_80386420, u32 *, 0x2C4)) == 0))) {
        return NULL;
    }
    return temp_r3;
}

void *fn_80114BE8(void) {
    return lbl_80386420;
}
