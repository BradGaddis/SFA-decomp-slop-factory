#include "types.h"

u32 fn_801D6BC0(u32 arg0) {
    u32 temp_r31;

    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF000135U);
    }
    temp_r31 = M2C_FIELD(arg0, u32 *, 0x1F3C);
    if (fn_801CC9E8(arg0, temp_r31) == 1) {
        return 0U;
    }
    fn_801CC9F8(arg0, temp_r31, 1);
    M2C_FIELD(arg0, s32 *, 0x44) = 1;
    return 0U;
}
