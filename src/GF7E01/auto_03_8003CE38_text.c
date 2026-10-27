#include "types.h"

void fn_8003CE38(void *arg0, u32 arg1, u32 arg2) {
    if (arg1 != 0U) {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 0x8000);
    } else {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0x7FFF);
    }
    if (arg2 != 0U) {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 0x4000);
        return;
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFBFFF);
}
