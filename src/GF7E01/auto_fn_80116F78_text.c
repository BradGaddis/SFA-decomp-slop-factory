#include "types.h"

M2C_UNK fn_80091020(s32, f32);
extern f32 lbl_8038A5D8;

void fn_80116F78(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x104) >= 0) {
        fn_80091020(M2C_FIELD(arg0, s32 *, 0x104), lbl_8038A5D8);
        M2C_FIELD(arg0, s32 *, 0x104) = -1;
    }
}
