#include "types.h"

void *fn_801E420C();                                /* extern */

u32 fn_801E53EC(u32 arg0) {
    void *temp_r3;

    temp_r3 = fn_801E420C();
    M2C_FIELD(temp_r3, u32 *, 0x58) = arg0;
    return (u32) temp_r3;
}
