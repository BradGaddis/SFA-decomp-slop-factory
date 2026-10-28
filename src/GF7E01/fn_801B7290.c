#include "types.h"

void fn_801B7290(u8 *arg0, u32 *arg1, u32 *arg2) {
    if (arg1 != NULL) {
        *arg1 = *(u32 *)(arg0 + 0x1368);
    }
    if (arg2 != NULL) {
        *arg2 = *(u32 *)(arg0 + 0x1370);
    }
}
