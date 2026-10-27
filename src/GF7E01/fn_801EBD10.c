#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKState;

s32 fn_801EBD10(void) {
    M2C_FIELD(&gTRKState, s32 *, 0x98) = 1;
    return 0;
}
