#include "types.h"

u32 fn_801DA35C(u32 arg0, u32 arg1) {
    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF000123U);
    }
    M2C_FIELD(arg0, u32 *, 0xD38) = arg1;
    if (arg1 != 0) {
        fn_801D950C(arg0, 0xFU, 4U);
    }
    return 0U;
}
