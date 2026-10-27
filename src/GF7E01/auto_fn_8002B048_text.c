#include "types.h"

void *fn_8002B934();                                /* extern */
extern f32 lbl_803871F4;
extern f32 lbl_80387204;

void fn_8002B048(void *arg0) {
    void *temp_r3;

    temp_r3 = fn_8002B934();
    if (temp_r3 != NULL) {
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) (lbl_80387204 * (lbl_803871F4 * -M2C_FIELD(temp_r3, f32 *, 0x284)));
    }
}
