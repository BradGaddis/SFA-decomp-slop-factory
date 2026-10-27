#include "types.h"

M2C_UNK fn_80091020(s32, f32);                      /* extern */
extern f32 lbl_803871EC;

void fn_8002B684(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x13C) != -1) {
        fn_80091020(M2C_FIELD(arg0, s32 *, 0x13C), lbl_803871EC);
    }
}
