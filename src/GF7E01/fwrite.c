#include "types.h"

M2C_UNK __begin_critical_region(M2C_UNK);           /* extern */
M2C_UNK __end_critical_region(M2C_UNK);             /* extern */

u32 fwrite(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 temp_r31;

    __begin_critical_region(2);
    temp_r31 = __fwrite(arg0, arg1, arg2, arg3);
    __end_critical_region(2);
    return temp_r31;
}
