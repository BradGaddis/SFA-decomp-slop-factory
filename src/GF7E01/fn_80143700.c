#include "types.h"

extern u32 lbl_803866FC;

u32 fn_80143700(u32 arg0) {
    u32 old = lbl_803866FC;
    u32 level = OSDisableInterrupts();
    lbl_803866FC = arg0;
    OSRestoreInterrupts(level);
    return old;
}
