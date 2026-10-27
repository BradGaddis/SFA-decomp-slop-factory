#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKState;

void TRKTargetSetInputPendingPtr(s32 arg0) {
    M2C_FIELD(&gTRKState, s32 *, 0xA0) = arg0;
}
