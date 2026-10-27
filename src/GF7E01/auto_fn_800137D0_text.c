#include "types.h"

M2C_UNK fn_80012534();                              /* extern */

s32 fn_800137D0(void *__restrict arg0, s32 arg1, void *arg2) {
    fn_80012534();
    if (arg2 != NULL) {
        M2C_FIELD(arg2, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0x24);
        M2C_FIELD(arg2, f32 *, 4) = (f32) M2C_FIELD(arg0, f32 *, 0x28);
        M2C_FIELD(arg2, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x2C);
    }
    return arg1;
}
