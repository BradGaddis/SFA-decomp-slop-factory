#include "types.h"

u32 fn_8017D228();                                  /* extern */

u32 fn_8017D254(u32 arg0) {
    u32 temp_r3;

    temp_r3 = fn_8017D228();
    M2C_FIELD(arg0, s16 *, 0x24) = 0;
    return temp_r3;
}
