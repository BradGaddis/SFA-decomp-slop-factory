#include "types.h"

extern void *lbl_80298300;

void fn_801E61A4(void * __restrict arg0) {
    void *self = arg0;
    M2C_UNK (*temp_r12)(u32);
    s32 var_r0;

    if ((void *) lbl_80298300 == NULL) {
        var_r0 = 0;
    } else if ((s32) M2C_FIELD(self, s32 *, 0) != 1) {
        var_r0 = 0;
    } else if ((u32) M2C_FIELD(self, u32 *, 0x14) == 0U) {
        var_r0 = 0;
    } else {
        var_r0 = 1;
    }
    if ((var_r0 == 1) && ((void *) lbl_80298300 != NULL)) {
        temp_r12 = M2C_FIELD(lbl_80298300, M2C_UNK (**)(u32), 0x14);
        if (temp_r12 != NULL) {
            temp_r12(M2C_FIELD(self, u32 *, 0x14));
        }
    }
}