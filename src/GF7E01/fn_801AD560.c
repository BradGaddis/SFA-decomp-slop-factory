#include "types.h"

void fn_801AD560(void *arg0, s32 *arg1, s32 *arg2) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x18) != 1) {
        *arg1 = 0;
        *arg2 = 0;
        return;
    }
    *arg1 = M2C_FIELD(arg0, s32 *, 0x1C);
    *arg2 = M2C_FIELD(arg0, s32 *, 0x20);
}
