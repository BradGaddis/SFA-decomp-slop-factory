#include "types.h"

extern u32 lbl_803869F4;
extern u8 *lbl_803869F8;

u32 *fn_80175858(void) {
    u32 *p;
    if (lbl_803869F4 != 0U) {
        p = (u32 *) lbl_803869F8;
        *--p = lbl_803869F4;
        lbl_803869F4 = 0U;
    } else {
        return NULL;
    }
    return p;
}
