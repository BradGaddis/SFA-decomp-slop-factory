#include "types.h"

u32 fn_801CEA44(u32 arg0);
u32 fn_801CEB3C(u32 arg0, u32 arg1);
void fn_801D8404(u32 arg0);

u32 fn_801D8664(u32 arg0) {
    s32 temp_ret;

        temp_ret = fn_801CEA44(arg0);
    if (temp_ret != 0) {
        return fn_801CEB3C(0U, 0xFF000138U);
    }
    M2C_FIELD(arg0, s32 *, 0x44) = 1;
    fn_801D8404(arg0);
    return 0U;
}
