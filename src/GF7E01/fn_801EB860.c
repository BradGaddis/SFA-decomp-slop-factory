#include "types.h"

/* MSR read has no C equivalent in MWCC. */
asm void fn_801EB860(void) {
    nofralloc
    mfmsr r3
    blr
}
