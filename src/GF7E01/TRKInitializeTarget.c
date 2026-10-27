#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKState;
__declspec(section ".data") extern s32 lbl_80383F60;

s32 TRKInitializeTarget(void) {
    M2C_FIELD(&gTRKState, s32 *, 0x98) = 1;
    M2C_FIELD(&gTRKState, u32 *, 0x8C) = fn_801EB860((u32) &gTRKState);
    lbl_80383F60 = 0xE0000000;
    return 0;
}
