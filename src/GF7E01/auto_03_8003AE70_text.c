#include "types.h"

s32 fn_8003AE70(void *arg0) {
    if (((u8) M2C_FIELD(arg0, u8 *, 0xE6) >= 4U) && ((u16) M2C_FIELD(arg0, u16 *, 0xEA) != 0) && ((u8) M2C_FIELD(arg0, u8 *, 0xF8) == 0) && ((u8) M2C_FIELD(arg0, u8 *, 0xF9) == 0)) {
        return 1;
    }
    return 0;
}
