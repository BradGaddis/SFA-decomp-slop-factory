#include "types.h"

s32 MWInitializeMutex(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x4C) = 3;
    return 0;
}
