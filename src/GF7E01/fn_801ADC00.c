#include "types.h"

void fn_801ADC00(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) + (M2C_FIELD(arg0, s32 *, 0xC) * (M2C_FIELD(arg0, s32 *, 8) - 1)));
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) -M2C_FIELD(arg0, s32 *, 0xC);
}
