#include "types.h"

u32 fn_801CEA04(M2C_UNK *);                         /* extern */
M2C_UNK fn_801CEA24(M2C_UNK *);                     /* extern */

u32 fn_801CCC00(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    M2C_UNK sp8;
    void *temp_r31;

    temp_r31 = (void *)(arg0 + (arg1 * 0x74));
    fn_801CEA24(&sp8);
    M2C_FIELD(temp_r31, u32 *, 0x1330) = arg2;
    M2C_FIELD(temp_r31, u32 *, 0x1334) = arg3;
    return fn_801CEA04(&sp8);
}
