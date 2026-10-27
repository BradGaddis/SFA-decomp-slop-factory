#include "types.h"

u32 fn_801CC52C(u32 arg0) {
    void *temp_r4;

    if (fn_801CEA44(arg0) != 0) {
        fn_801CEB3C(0U, 0xFF0001A4U);
        return 0U;
    }
    if (fn_801D946C(arg0, 6U) == 0) {
        return 0U;
    }
    temp_r4 = M2C_FIELD(arg0, void **, 0x210C);
    return M2C_FIELD(temp_r4, u32 (**)(u32, void *), 0x10)(arg0, temp_r4);
}
