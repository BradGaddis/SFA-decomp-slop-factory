#include "types.h"

M2C_UNK fn_8001234C();                              /* extern */

s32 fn_80013768(void *__restrict arg0, s32 arg1, void *arg2) {
    fn_8001234C();
    if (arg2 != NULL) {
        f32 a;
        f32 b;
        f32 c;
        a = M2C_FIELD(arg0, f32 *, 0x24);
        b = M2C_FIELD(arg0, f32 *, 0x28);
        M2C_FIELD(arg2, f32 *, 0) = a;
        c = M2C_FIELD(arg0, f32 *, 0x2C);
        M2C_FIELD(arg2, f32 *, 4) = b;
        M2C_FIELD(arg2, f32 *, 8) = c;
    }
    return arg1;
}
