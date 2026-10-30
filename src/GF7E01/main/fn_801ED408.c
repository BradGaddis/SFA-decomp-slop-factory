#include "types.h"

/* Two-instruction trap stub: unconditional trap, then return. */
asm void fn_801ED408(void) {
    nofralloc
    twi 31, r0, 0
    blr
}
