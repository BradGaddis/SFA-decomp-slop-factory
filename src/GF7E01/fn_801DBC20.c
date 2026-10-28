#include "types.h"

s32 fn_801D97F4(u32);                               /* extern */

u32 fn_801DBC20(u32 arg0) {
    s32 var_r0;

    if (fn_801D946C(arg0, 5U) == 0) {
        return 0U;
    }
    if ((fn_801DB158(arg0, 6U) != 1) && (fn_801CC9E8(arg0, M2C_FIELD(arg0, u32 *, 0x20D0)) == 1)) {
        if (fn_801D946C(arg0, 0xFU) == 0) {
            var_r0 = 1;
        } else if (fn_801D97F4(arg0) == 0) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
        if (var_r0 != 0) {
            fn_801DB168(arg0, 6U, 1U);
        }
    }
    if ((fn_801DB178(arg0, 6U) != 1) && (fn_801CCA08(arg0, M2C_FIELD(arg0, u32 *, 0x20D0)) == 1)) {
        fn_801DB188(arg0, 6U, 1U);
    }
    return 0U;
}
