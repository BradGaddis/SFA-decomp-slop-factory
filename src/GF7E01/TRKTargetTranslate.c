#include "types.h"

__declspec(section ".data") extern M2C_UNK gTRKCPUState;
__declspec(section ".data") extern u32 lbl_80383F60;

u32 TRKTargetTranslate(u32 arg0) {
    if (((arg0 < (u32) lbl_80383F60) || (arg0 >= (u32) (lbl_80383F60 + 0x4000)) || !(M2C_FIELD(&gTRKCPUState, s32 *, 0x238) & 3)) && ((arg0 < 0x7E000000U) || (arg0 > 0x80000000U))) {
        return (arg0 & 0x3FFFFFFF) | 0x80000000;
    }
    return arg0;
}
