#include "types.h"

extern void *lbl_80386450;

s32 fn_80126E1C(s32 arg0) {
    if ((void *) lbl_80386450 == NULL) {
        return -1;
    }
    if ((s32) M2C_FIELD(lbl_80386450, s32 *, 0x6DC) == arg0) {
        return M2C_FIELD(lbl_80386450, s32 *, 0x6E0);
    }
    return -1;
}
