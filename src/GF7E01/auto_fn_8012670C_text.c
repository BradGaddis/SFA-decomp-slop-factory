#include "types.h"

extern void *lbl_80386450;
extern f32 lbl_8038A904;

s32 fn_8012670C(void) {
    if ((void *) lbl_80386450 == NULL) {
        return 0;
    }
    if ((s32) M2C_FIELD(lbl_80386450, s32 *, 0x11C) == 0) {
        return 0;
    }
    return (s32) (lbl_8038A904 * M2C_FIELD(lbl_80386450, f32 *, 0x1D4));
}
