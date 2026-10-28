#include "types.h"

extern u32 OSDisableInterrupts();
extern void OSRestoreInterrupts(u32);
extern void *lbl_803868D8;

void *fn_80158154(void *arg0) {
    void *old;
    u32 enabled;

    old = lbl_803868D8;
    enabled = OSDisableInterrupts();
    lbl_803868D8 = arg0;
    OSRestoreInterrupts(enabled);
    return old;
}
