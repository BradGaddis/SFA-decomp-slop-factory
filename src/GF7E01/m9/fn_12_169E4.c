#include "types.h"

void fn_12_169E4(void *arg0) {
    u32 temp_r3;

    temp_r3 = M2C_FIELD(arg0, u32 *, 0x150);
    if (temp_r3 != 0) {
        fn_80094DD0(temp_r3);
        M2C_FIELD(arg0, u32 *, 0x150) = 0U;
    }
}
