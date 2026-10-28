#include "types.h"

extern u8 *lbl_80386780;

u8 *fn_80146114(void) {
    u8 *p = lbl_80386780;

    if (p == NULL) {
        return p;
    }
    lbl_80386780 = *(u8 **)(p + 8);
    return p;
}
