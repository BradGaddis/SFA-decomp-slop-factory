#include "types.h"

extern u32 lbl_803868CC;

u32 fn_80156AF8(u32 arg0) {
    u32 old = lbl_803868CC;
    u32 level = OSDisableInterrupts();
    lbl_803868CC = arg0;
    OSRestoreInterrupts(level);
    return old;
}
