#include "types.h"

s32 fn_800F5414(u32);                               /* extern */

void fn_800EF7EC(void *arg0, u32 arg1, f32 farg0, f32 farg1) {
    M2C_FIELD(arg0, f32 *, 0x24) = farg0;
    M2C_FIELD(arg0, f32 *, 0x2C) = farg1;
    if (arg1 != 0U) {
        M2C_FIELD(arg0, s32 *, 0x30) = fn_800F5414(arg1);
    }
}
