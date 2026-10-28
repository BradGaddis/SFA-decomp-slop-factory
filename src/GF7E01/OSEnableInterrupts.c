#include "types.h"

BOOL OSEnableInterrupts(void);

asm BOOL OSEnableInterrupts(void) {
    nofralloc
    mfmsr   r3
    ori     r4, r3, 0x8000
    mtmsr   r4
    rlwinm  r3, r3, 17, 31, 31
    blr
}
