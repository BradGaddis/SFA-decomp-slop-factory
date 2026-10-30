#include "types.h"

/* Unconditional trap stub: the shipped routine is two instructions. */
asm void fn_801ED408(void) {
    nofralloc
    twi 31, r0, 0
    blr
}
