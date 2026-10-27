#include "types.h"

u32 fn_801DA284(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF000129U);
    }
    if (arg1 != 0) {
        M2C_FIELD(arg0, u32 *, 0xFFC) = arg1;
        M2C_FIELD(arg0, u32 *, 0x100C) = arg2;
        M2C_FIELD(arg0, u32 *, 0x1010) = arg3;
        fn_801D950C(arg0, 0xFU, 5U);
        fn_801D950C(arg0, 0x47U, 0U);
    } else {
        fn_801D950C(arg0, 0x47U, 1U);
        fn_801D950C(arg0, 0xFU, 1U);
        M2C_FIELD(arg0, u32 *, 0x1010) = arg3;
        M2C_FIELD(arg0, u32 *, 0x100C) = arg2;
        M2C_FIELD(arg0, u32 *, 0xFFC) = 0U;
    }
    return 0U;
}
