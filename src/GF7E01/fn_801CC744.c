#include "types.h"

/* Retail keeps this pair-of-words update in registers r3:r4 with a computed
   carry into the low word; the exact sequence is transcribed below. */
asm void fn_801CC744(void) {
    nofralloc
    cmplw r5, r4
    bge _cmp_done
    li r4, 0x1
    li r6, 0x0
    b _add
_cmp_done:
    li r4, 0x0
    li r6, 0x0
_add:
    srawi r0, r3, 31
    addc r3, r3, r4
    mr r4, r5
    blr
}
