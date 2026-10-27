#include "types.h"

M2C_UNK fn_80012164();                              /* extern */

s32 fn_80013700(void *arg0, s32 arg1, void *arg2) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;

    fn_80012164();
    if (arg2 != NULL) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x24);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x28);
        M2C_FIELD(arg2, f32 *, 0) = temp_f0;
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x2C);
        M2C_FIELD(arg2, f32 *, 4) = temp_f1;
        M2C_FIELD(arg2, f32 *, 8) = temp_f0;
    }
    return arg1;
}
