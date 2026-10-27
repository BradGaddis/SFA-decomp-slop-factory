#include "types.h"

M2C_UNK fn_80091020(M2C_UNK, f32);                           /* extern */
extern f32 lbl_80387438;

void fn_8003A594(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x100) >= 0) {
        fn_80091020(M2C_FIELD(arg0, s32 *, 0x100), lbl_80387438);
    }
}
