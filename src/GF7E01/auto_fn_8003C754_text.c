#include "types.h"

f32 fn_8015EFD0(s32);                               /* extern */
f32 fn_8015F068(s32);                               /* extern */

void fn_8003C754(void *arg0, void *arg1) {
    f32 temp_f31;

    temp_f31 = fn_8015EFD0(M2C_FIELD(arg1, s32 *, 4));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 8) * fn_8015F068(M2C_FIELD(arg1, s32 *, 4)));
    M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f31 * (M2C_FIELD(arg1, f32 *, 8) * fn_8015F068(M2C_FIELD(arg1, s32 *, 0))));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f31 * (M2C_FIELD(arg1, f32 *, 8) * fn_8015EFD0(M2C_FIELD(arg1, s32 *, 0))));
}
