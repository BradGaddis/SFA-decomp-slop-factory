#include "types.h"

extern u32 lbl_80386674;

u32 fn_8013FD8C(u32 arg0) {
    u32 old = lbl_80386674;
    u32 level = OSDisableInterrupts();
    lbl_80386674 = arg0;
    OSRestoreInterrupts(level);
    return old;
}
