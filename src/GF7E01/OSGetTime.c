#include "types.h"

/* The shipped routine is a timebase re-read loop; mftb has no C equivalent. */
asm u64 OSGetTime(void) {
    nofralloc
    mftb r3, 269
    mftb r4, 268
    mftb r5, 269
    cmpw r3, r5
    bne OSGetTime
    blr
}
