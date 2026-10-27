#include "types.h"

u32 fn_801D6A94(u32 arg0, u32 arg1) {
    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF000137U);
    }
    M2C_FIELD(arg0, s32 *, 0x968) = 0;
    return fn_801DB198(arg0, 6U, 0xCU, arg1, 0U);
}
