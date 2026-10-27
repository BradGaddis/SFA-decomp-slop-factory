#include "types.h"

extern void *lbl_80386068;

s32 fn_800AA0B8(s32 *arg0) {
    if ((void *) lbl_80386068 != NULL) {
        if (arg0 != NULL) {
            *arg0 = M2C_FIELD(lbl_80386068, s32 *, 0x50);
        }
        return M2C_FIELD(lbl_80386068, u16 *, 8) != 0;
    }
    return 0;
}
