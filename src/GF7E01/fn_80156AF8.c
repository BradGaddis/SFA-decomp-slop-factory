#include "types.h"

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);

extern u32 lbl_803868CC;

u32 fn_80156AF8(u32 arg0) {
    u32 old;
    s32 level;

    old = lbl_803868CC;
    level = OSDisableInterrupts();
    lbl_803868CC = arg0;
    OSRestoreInterrupts(level);
    return old;
}
