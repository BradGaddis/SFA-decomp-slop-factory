#include "types.h"

void fn_801E04BC(void *arg0, u32 arg1) {
    u32 temp_r3;

    temp_r3 = M2C_FIELD(arg0, u32 *, 0x4C);
    if (temp_r3 != 0) {
        fn_801A81F8(temp_r3, arg1);
    }
}
