#include "types.h"

asm void fn_801B0760(void) {
    nofralloc
    li r0, 7
    oris r0, r0, 7
    mtspr 919, r0
    blr
}
