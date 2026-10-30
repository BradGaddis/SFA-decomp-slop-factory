#include "types.h"

void fn_12_5CB4(void *arg0) {
    s32 temp_r3;

    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r3 >= 0) {
        fn_80067B58((u32) temp_r3);
    }
}
