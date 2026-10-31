#include "types.h"

asm void TRK_flush_cache(register u32 addr, register u32 nBytes) {
    nofralloc
    lis r5, 0xffff
    ori r5, r5, 0xfff1
    and r5, r5, addr
    subf addr, r5, addr
    add nBytes, nBytes, addr
flushLoop:
    dcbst r0, r5
    dcbf r0, r5
    sync
    icbi r0, r5
    addic r5, r5, 8
    subic. nBytes, nBytes, 8
    bge flushLoop
    isync
    blr
}
