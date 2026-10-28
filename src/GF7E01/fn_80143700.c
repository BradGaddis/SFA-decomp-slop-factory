#include "types.h"

extern u32 OSDisableInterrupts();
extern void OSRestoreInterrupts(u32);
extern u32 lbl_803866FC;

u32 fn_80143700(u32 arg0) {
    u32 old;
    u32 enabled;

    old = lbl_803866FC;
    enabled = OSDisableInterrupts();
    lbl_803866FC = arg0;
    OSRestoreInterrupts(enabled);
    return old;
}
