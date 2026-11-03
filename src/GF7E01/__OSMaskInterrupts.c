#include <dolphin.h>

asm BOOL OSDisableInterrupts(void);
asm BOOL OSRestoreInterrupts(register BOOL level);
u32 SetInterruptMask(OSInterruptMask mask, OSInterruptMask current);
OSInterruptMask __OSMaskInterrupts(OSInterruptMask global);

OSInterruptMask __OSMaskInterrupts(OSInterruptMask global) {
    BOOL enabled;
    OSInterruptMask prev;
    OSInterruptMask local;
    OSInterruptMask mask;

    enabled = OSDisableInterrupts();
    prev = *(OSInterruptMask *)OSPhysicalToCached(0x00C4);
    local = *(OSInterruptMask *)OSPhysicalToCached(0x00C8);
    mask = ~(prev | local) & global;
    global |= prev;
    *(OSInterruptMask *)OSPhysicalToCached(0x00C4) = global;
    while (mask) {
        mask = SetInterruptMask(mask, global | local);
    }
    OSRestoreInterrupts(enabled);
    return prev;
}
