#include "types.h"

u32 fn_801CC628(u32 arg0, u32 arg1) {
    void *temp_r5;

    if (fn_801CEA44(arg0) != 0) {
        fn_801CEB3C(0U, 0xFF0001A2U);
        return 0U;
    }
    if (fn_801D946C(arg0, 6U) == 0) {
        return 0U;
    }
    temp_r5 = M2C_FIELD(arg0, void **, 0x210C);
    return M2C_FIELD(temp_r5, u32 (**)(u32, u32, void *), 8)(arg0, arg1, temp_r5);
}
