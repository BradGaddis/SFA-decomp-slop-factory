#include <dolphin.h>

asm BOOL OSDisableInterrupts(void);
asm BOOL OSRestoreInterrupts(register BOOL level);
u32 fn_80132EDC(OSInterruptMask mask, OSInterruptMask current);
OSInterruptMask __OSUnmaskInterrupts(OSInterruptMask global);

OSInterruptMask __OSUnmaskInterrupts(OSInterruptMask global) {
    BOOL enabled;
    OSInterruptMask prev;
    OSInterruptMask local;
    OSInterruptMask mask;

    enabled = OSDisableInterrupts();
    prev = *(OSInterruptMask *)OSPhysicalToCached(0x00C4);
    local = *(OSInterruptMask *)OSPhysicalToCached(0x00C8);
    mask = (prev | local) & global;
    global = prev & ~global;
    *(OSInterruptMask *)OSPhysicalToCached(0x00C4) = global;
    while (mask) {
        mask = fn_80132EDC(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}
