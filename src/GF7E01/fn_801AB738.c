#include "types.h"

u32 fn_801AB738(u32 arg0, u32 arg1) {
    if (arg0 != 0) {
        M2C_FIELD(arg0, s16 *, 0xA0) = (s16) arg1;
        return arg0;
    }
    return arg0;
}
