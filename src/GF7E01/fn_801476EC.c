#include "types.h"

extern u32 lbl_803867F0;

u32 fn_801476EC(u32 arg0) {
    u32 old = lbl_803867F0;
    u32 level = OSDisableInterrupts();
    lbl_803867F0 = arg0;
    OSRestoreInterrupts(level);
    return old;
}
