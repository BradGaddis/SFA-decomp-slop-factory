#include "types.h"

typedef u32 OSInterruptMask;

BOOL OSDisableInterrupts(void);
void OSRestoreInterrupts(BOOL level);
OSInterruptMask fn_80132EDC(OSInterruptMask mask, OSInterruptMask current);

OSInterruptMask __OSMaskInterrupts(OSInterruptMask global) {
    BOOL enabled;
    OSInterruptMask prev;
    OSInterruptMask local;
    OSInterruptMask mask;

    enabled = OSDisableInterrupts();
    prev = *(volatile OSInterruptMask*) 0x800000C4;
    local = *(volatile OSInterruptMask*) 0x800000C8;
    mask = ~(prev | local) & global;
    global |= prev;
    *(volatile OSInterruptMask*) 0x800000C4 = global;
    while (mask) {
        mask = fn_80132EDC(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}
