#include "types.h"

extern u32 lbl_80386738;

u32 fn_80143FE4(u32 arg0) {
    u32 old = lbl_80386738;
    u32 level = OSDisableInterrupts();
    lbl_80386738 = arg0;
    OSRestoreInterrupts(level);
    return old;
}
