#include "types.h"

/* The dead epilogue of OSExec.c `asm void Run` (src/sdk/os/OSExec.c): Run's
 * body ends with `mtlr r31; blr` and the trailing restore-and-return after the
 * blr is unreachable, so the split carves it as its own symbol. It is the
 * vendor's hand-written asm (no C body can emit an unreachable epilogue). */
asm void fn_80130624(void) {
    nofralloc
    lwz r0, 0x1c(r1)
    lwz r31, 0x14(r1)
    addi r1, r1, 0x18
    mtlr r0
    blr
}
