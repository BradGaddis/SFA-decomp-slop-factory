#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKCPUState;

s32 fn_801EBF48(void) {
    return M2C_FIELD(&gTRKCPUState, s32 *, 0x80);
}
