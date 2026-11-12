#include "types.h"

extern void ICFlashInvalidate(void);

asm void fn_801305FC(register void* entryPoint) {
    nofralloc
    mflr r0
    stw r0, 4(r1)
    stwu r1, -0x18(r1)
    stw r31, 0x14(r1)
    mr r31, entryPoint
    bl ICFlashInvalidate
    sync
    isync
    mtlr r31
    blr
}
