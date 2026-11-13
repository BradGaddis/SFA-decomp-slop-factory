#include "types.h"

__declspec(section ".data") extern u32 lbl_8036A4E0;
extern u32 lbl_8036A4E8;

u32 fn_801B21B8(u32 *arg0) {
    M2C_UNK (*temp_r12)(s32);
    s32 var_r0;

    lbl_8036A4E0 = (unsigned int)(arg0);
    if (arg0 == 0) {
        var_r0 = -1;
    } else if ((s32) *arg0 == 1) {
        var_r0 = -1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        M2C_FIELD((void *)(uintptr_t)lbl_8036A4E8, s32 *, 8) = 0xFF020103;
        temp_r12 = M2C_FIELD((void *)(uintptr_t)lbl_8036A4E8, M2C_UNK (**)(s32), 0);
        if (temp_r12 != NULL) {
            temp_r12(M2C_FIELD((void *)(uintptr_t)lbl_8036A4E8, s32 *, 4));
        }
        return 0xFF020103U;
    }
    *arg0 = 1;
    return 0U;
}
