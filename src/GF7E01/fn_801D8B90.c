#include "types.h"

u32 fn_801D8B90(u32 arg0, u32 arg1) {
    void *temp_r3;

    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF00015CU);
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0x34C8);
    if (temp_r3 == NULL) {
        return 0U;
    }
    M2C_FIELD(temp_r3, u32 *, 0xDD4) = arg1;
    return 0U;
}
