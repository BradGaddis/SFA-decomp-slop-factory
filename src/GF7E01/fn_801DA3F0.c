#include "types.h"

u32 fn_801DA3F0(u32 arg0, u32 arg1) {
    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF000124U);
    }
    M2C_FIELD(arg0, u32 *, 0xD40) = arg1;
    return 0U;
}
