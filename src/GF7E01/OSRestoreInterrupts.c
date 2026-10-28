#include "types.h"

asm void OSRestoreInterrupts(register BOOL level) {
    nofralloc
    cmpwi level, 0
    mfmsr r4
    beq restoreOff
    ori r5, r4, 0x8000
    b restoreSet
restoreOff:
    rlwinm r5, r4, 0, 17, 15
restoreSet:
    mtmsr r5
    extrwi r3, r4, 1, 16
    blr
}
