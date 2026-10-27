#include "types.h"

s32 fn_80040EE0(void *arg0) {
    return *M2C_FIELD(arg0, s32 **, 0x80) == M2C_FIELD(arg0, s32 *, 0x8C);
}
