#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKState;

s32 TRKTargetStopped(void) {
    return M2C_FIELD(&gTRKState, s32 *, 0x98);
}
