#include "types.h"

void fn_8013AC14(void);

asm void __DBExceptionDestination(void) {
    nofralloc
    mfmsr r3
    ori r3, r3, 0x30
    mtmsr r3
    b fn_8013AC14
}
