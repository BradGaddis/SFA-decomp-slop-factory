#include "types.h"

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32);

extern u32 lbl_80386678;

u32 fn_8013FDD0(u32 arg0) {
    u32 old;
    s32 level;

    old = lbl_80386678;
    level = OSDisableInterrupts();
    lbl_80386678 = arg0;
    OSRestoreInterrupts(level);
    return old;
}
