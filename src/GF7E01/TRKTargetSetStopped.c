#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKState;

void TRKTargetSetStopped(s32 arg0) {
    M2C_FIELD(&gTRKState, s32 *, 0x98) = arg0;
}
