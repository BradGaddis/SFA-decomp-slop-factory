#include "types.h"

u32 __pool_alloc(u32 arg0, u32 arg1) {
    if (arg1 == 0) {
        return 0U;
    }
    if (arg1 > -0x31U) {
        return 0U;
    }
    if (arg1 <= 0x44U) {
        return fn_801F1D4C(arg0, arg1);
    }
    return fn_801F2388(arg0, arg1);
}
