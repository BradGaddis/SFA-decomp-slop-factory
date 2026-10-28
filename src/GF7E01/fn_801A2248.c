#include "types.h"

void fn_801981EC(u32);

void fn_801A2248(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x98) = arg1;
    if ((u32) M2C_FIELD(arg0, u32 *, 4) != 0U) {
        fn_801981EC(M2C_FIELD(arg0, u32 *, 4));
    }
}
